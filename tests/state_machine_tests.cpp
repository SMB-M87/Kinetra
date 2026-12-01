// Contract tests for kinetra::StateMachine (include/kinetra/simulation/state_machine.h).
#include <kinetra/simulation/state_machine.h>

#include <doctest/doctest.h>

#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

using kinetra::memory_of;
using kinetra::NoMemory;
using kinetra::StateMachine;
using kinetra::StateWithMemory;

namespace {
/// The owner of the test machines: a log of the hooks, in order.
struct Owner {
    std::vector<std::string> log;
};

/// A state with hooks that take the owner, as an application's state does.
struct Wander {
    int steps{};
    void on_enter(Owner &owner) { owner.log.push_back("enter wander"); }
    void on_exit(Owner &owner) { owner.log.push_back("exit wander"); }
};

/// A state whose data holds for one visit, built from an argument.
struct Pursue {
    int cycles{};
    Pursue() = default;
    explicit Pursue(int start) : cycles(start) {}
    void on_enter(Owner &owner) { owner.log.push_back("enter pursue " + std::to_string(cycles)); }
    void on_exit(Owner &owner) { owner.log.push_back("exit pursue"); }
};

/// A state with data that outlives a visit, as Dotio's recovering enemy keeps the shelter
/// search that failed, and data that does not.
struct Recover {
    struct Memory {
        std::optional<int> failed_search;
    };
    Memory memory;
    int reloads{};
    void on_enter(Owner &owner) {
        owner.log.push_back("enter recover " + std::to_string(memory.failed_search.value_or(-1)));
    }
};

/// A state without hooks or memory.
struct Idle {};

/// A state whose hooks take nothing.
struct Quiet {
    static inline int entered = 0;
    static inline int left = 0;
    void on_enter() { ++entered; }
    void on_exit() { ++left; }
};

/// A state that cannot be built.
struct Broken {
    Broken() { throw std::runtime_error("cannot build"); }
};

/// A state whose exit hook throws.
struct Stuck {
    void on_exit(Owner &) { throw std::runtime_error("cannot leave"); }
};

/// A state whose enter hook throws.
struct Fragile {
    void on_enter(Owner &) { throw std::runtime_error("cannot enter"); }
};

using Enemy = StateMachine<Wander, Pursue, Recover>;

struct JumpyOwner;
/// A state whose exit hook changes the state, which a machine refuses; once `machine_free`,
/// it leaves quietly.
struct Jumpy {
    bool machine_free{};
    void on_exit(JumpyOwner &owner);
    void on_exit() {}
};
/// The owner of a machine that Jumpy's exit hook reaches.
struct JumpyOwner {
    StateMachine<Jumpy, Idle> *machine{};
};
void Jumpy::on_exit(JumpyOwner &owner) {
    if (!machine_free)
        owner.machine->change<Jumpy>(owner);
}
using Restless = StateMachine<Jumpy, Idle>;

/// Every hook call of `owner` since the last call, then a clean log.
std::vector<std::string> take(Owner &owner) {
    auto log = std::move(owner.log);
    owner.log.clear();
    return log;
}
} // namespace

static_assert(StateWithMemory<Recover>);
static_assert(!StateWithMemory<Wander>);
static_assert(!StateWithMemory<Idle>);
static_assert(std::is_same_v<memory_of<Recover>, Recover::Memory>);
static_assert(std::is_same_v<memory_of<Wander>, NoMemory>);
static_assert(Enemy::size == 3);
static_assert(Enemy::index_of<Recover> == 2);
static_assert(std::is_copy_constructible_v<Enemy>);

TEST_CASE("a state machine starts in its first state or the one it is given, without hooks") {
    Enemy first;
    CHECK(first.is<Wander>());
    CHECK(first.index() == 0);
    REQUIRE(first.get_if<Wander>() != nullptr);
    CHECK(first.get_if<Pursue>() == nullptr);

    Enemy given(Pursue{4});
    CHECK(given.is<Pursue>());
    CHECK(given.index() == 1);
    CHECK(given.get_if<Pursue>()->cycles == 4);
}

TEST_CASE("visit calls the visitor with the current state and returns its result") {
    Enemy enemy(Pursue{2});
    const auto name = enemy.visit([](auto &state) -> std::string {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(state)>, Pursue>)
            return "pursue " + std::to_string(state.cycles);
        else
            return "other";
    });
    CHECK(name == "pursue 2");

    enemy.visit([](auto &state) {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(state)>, Pursue>)
            state.cycles = 7;
    });
    const Enemy &read = enemy;
    CHECK(read.visit([](const auto &state) { return sizeof(state) > 0; }));
    CHECK(read.get_if<Pursue>()->cycles == 7);
}

TEST_CASE("a change calls the old state's exit hook, then the new state's enter hook") {
    Owner owner;
    Enemy enemy;
    auto &pursue = enemy.change<Pursue>(owner, 3);
    CHECK(pursue.cycles == 3);
    CHECK(enemy.is<Pursue>());
    CHECK(take(owner) == std::vector<std::string>{"exit wander", "enter pursue 3"});

    enemy.change<Wander>(owner);
    CHECK(take(owner) == std::vector<std::string>{"exit pursue", "enter wander"});
}

TEST_CASE("a change starts the new state's data afresh, also for a change to the same type") {
    Owner owner;
    Enemy enemy;
    enemy.change<Pursue>(owner, 1);
    enemy.get_if<Pursue>()->cycles = 5;
    enemy.change<Pursue>(owner);
    CHECK(enemy.get_if<Pursue>()->cycles == 0);
    CHECK(take(owner) ==
          std::vector<std::string>{"exit wander", "enter pursue 1", "exit pursue", "enter pursue 0"});
}

TEST_CASE("hooks that take nothing run, and states without hooks change silently") {
    Quiet::entered = Quiet::left = 0;
    StateMachine<Idle, Quiet> machine;
    int context = 0;
    machine.change<Quiet>(context);
    CHECK(Quiet::entered == 1);
    CHECK(Quiet::left == 0);
    machine.change<Idle>(context);
    CHECK(Quiet::left == 1);
    CHECK(machine.is<Idle>());
}

TEST_CASE("a state's memory outlives its visit while the rest of its data does not") {
    Owner owner;
    Enemy enemy;
    auto &recover = enemy.change<Recover>(owner);
    CHECK_FALSE(recover.memory.failed_search.has_value());
    recover.memory.failed_search = 12;
    recover.reloads = 3;

    enemy.change<Pursue>(owner);
    CHECK(enemy.memory<Recover>().failed_search == 12);

    auto &again = enemy.change<Recover>(owner);
    CHECK(again.memory.failed_search == 12);
    CHECK(again.reloads == 0);
    // The enter hook already sees the memory it was given.
    CHECK(take(owner).back() == "enter recover 12");
}

TEST_CASE("the memory a state is built with gives way to the kept memory on entry") {
    Owner owner;
    Enemy enemy;
    Recover built;
    built.memory.failed_search = 99;
    enemy.change<Recover>(owner, built);
    CHECK_FALSE(enemy.get_if<Recover>()->memory.failed_search.has_value());
}

TEST_CASE("the first state keeps the memory it was built with") {
    Recover built;
    built.memory.failed_search = 5;
    StateMachine<Recover, Idle> machine(built);
    CHECK(machine.memory<Recover>().failed_search == 5);
    Owner owner;
    machine.change<Idle>(owner);
    CHECK(machine.memory<Recover>().failed_search == 5);
}

TEST_CASE("memory() reads the current state's memory and sets the next visit's") {
    Owner owner;
    Enemy enemy;
    enemy.memory<Recover>().failed_search = 4;
    enemy.change<Recover>(owner);
    CHECK(enemy.get_if<Recover>()->memory.failed_search == 4);

    enemy.get_if<Recover>()->memory.failed_search = 6;
    CHECK(enemy.memory<Recover>().failed_search == 6);
    const Enemy &read = enemy;
    CHECK(read.memory<Recover>().failed_search == 6);

    // Clearing it while the state is not current, as on a respawn.
    enemy.change<Wander>(owner);
    enemy.memory<Recover>().failed_search.reset();
    CHECK_FALSE(enemy.change<Recover>(owner).memory.failed_search.has_value());
}

TEST_CASE("a change during a visit takes effect at once and keeps the visited state alive") {
    Owner owner;
    Enemy enemy(Pursue{8});
    std::vector<std::string> seen;
    enemy.visit([&](auto &state) {
        if constexpr (std::is_same_v<std::remove_cvref_t<decltype(state)>, Pursue>) {
            enemy.change<Recover>(owner);
            seen.push_back(enemy.is<Recover>() ? "now recover" : "still pursue");
            // The state this visit runs on is still the one it started on.
            seen.push_back("cycles " + std::to_string(state.cycles));
            enemy.visit([&](auto &inner) {
                seen.push_back(std::is_same_v<std::remove_cvref_t<decltype(inner)>, Recover>
                                   ? "nested recover"
                                   : "nested other");
            });
        }
    });
    CHECK(seen == std::vector<std::string>{"now recover", "cycles 8", "nested recover"});
    CHECK(take(owner) == std::vector<std::string>{"exit pursue", "enter recover -1"});
    CHECK(enemy.is<Recover>());
}

TEST_CASE("two changes during one visit leave the last state current") {
    Owner owner;
    Enemy enemy;
    enemy.visit([&](auto &) {
        enemy.change<Pursue>(owner, 1);
        enemy.change<Recover>(owner);
    });
    CHECK(enemy.is<Recover>());
    CHECK(take(owner) ==
          std::vector<std::string>{"exit wander", "enter pursue 1", "exit pursue", "enter recover -1"});
    // The memory went with each change, so the next visit of Recover starts from it.
    enemy.get_if<Recover>()->memory.failed_search = 2;
    enemy.change<Wander>(owner);
    CHECK(enemy.memory<Recover>().failed_search == 2);
}

TEST_CASE("a change during a visit that then throws still holds") {
    Owner owner;
    Enemy enemy;
    CHECK_THROWS_AS(enemy.visit([&](auto &) {
        enemy.change<Pursue>(owner, 2);
        throw std::runtime_error("decision failed");
    }),
                    std::runtime_error);
    CHECK(enemy.is<Pursue>());
    CHECK(enemy.get_if<Pursue>()->cycles == 2);
}

TEST_CASE("a hook that changes the state throws and leaves the change it was part of") {
    Restless machine;
    JumpyOwner owner{&machine};
    CHECK_THROWS_AS(machine.change<Idle>(owner), std::logic_error);
    CHECK(machine.is<Jumpy>());
    // The refused change left no change in progress.
    int context = 0;
    machine.get_if<Jumpy>()->machine_free = true;
    machine.change<Idle>(context);
    CHECK(machine.is<Idle>());
}

TEST_CASE("a state that cannot be built or left changes nothing") {
    Owner owner;
    StateMachine<Stuck, Broken, Idle> machine;
    CHECK_THROWS_AS(machine.change<Broken>(owner), std::runtime_error);
    CHECK(machine.is<Stuck>());
    CHECK_THROWS_AS(machine.change<Idle>(owner), std::runtime_error);
    CHECK(machine.is<Stuck>());
}

TEST_CASE("a state whose enter hook throws is current all the same") {
    Owner owner;
    StateMachine<Idle, Fragile> machine;
    CHECK_THROWS_AS(machine.change<Fragile>(owner), std::runtime_error);
    CHECK(machine.is<Fragile>());
    // The machine is not left in a change.
    machine.change<Idle>(owner);
    CHECK(machine.is<Idle>());
}

TEST_CASE("a copy of a state machine goes on independently") {
    Owner owner;
    Enemy enemy;
    enemy.change<Recover>(owner).memory.failed_search = 1;
    Enemy copy = enemy;
    copy.get_if<Recover>()->memory.failed_search = 2;
    copy.change<Wander>(owner);
    CHECK(enemy.is<Recover>());
    CHECK(enemy.memory<Recover>().failed_search == 1);
    CHECK(copy.memory<Recover>().failed_search == 2);
}

TEST_CASE("a copy made during a visit holds the state entered in it") {
    Owner owner;
    Enemy enemy;
    std::optional<Enemy> copy;
    enemy.visit([&](auto &) {
        enemy.change<Pursue>(owner, 6);
        copy = enemy;
    });
    REQUIRE(copy.has_value());
    CHECK(copy->is<Pursue>());
    copy->visit([](auto &) {});
    CHECK(copy->get_if<Pursue>()->cycles == 6);
    copy->change<Wander>(owner);
    CHECK(copy->is<Wander>());
}
