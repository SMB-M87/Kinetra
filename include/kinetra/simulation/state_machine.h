#pragma once

#include <concepts>
#include <cstddef>
#include <list>
#include <stdexcept>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>

namespace kinetra {

/// The memory of a state that declares none: nothing.
struct NoMemory {};

/// A state that keeps data beyond one visit: it declares a nested type `Memory` and holds a
/// public data member `memory` of that type. A StateMachine keeps that member while the state
/// is not current and gives it back to the state each time it is entered, so it outlives a
/// visit while the rest of the state starts afresh.
template <class State>
concept StateWithMemory = requires(State &state) {
    typename State::Memory;
    requires std::same_as<std::remove_cvref_t<decltype(state.memory)>, typename State::Memory>;
};

namespace detail {
template <class State> struct MemoryOf {
    using type = NoMemory;
};
template <StateWithMemory State> struct MemoryOf<State> {
    using type = typename State::Memory;
};

template <class T, class... Ts> constexpr std::size_t count_of = (std::size_t{std::same_as<T, Ts>} + ... + 0);

template <class T, class First, class... Rest> constexpr std::size_t index_in() {
    if constexpr (std::same_as<T, First>)
        return 0;
    else
        return 1 + index_in<T, Rest...>();
}

template <class... Ts> constexpr bool distinct = ((count_of<Ts, Ts...> == 1) && ...);
} // namespace detail

/// The type of the data that `State` keeps beyond a visit: `State::Memory` for a
/// StateWithMemory, NoMemory for any other state.
template <class State> using memory_of = typename detail::MemoryOf<State>::type;

/// A state a StateMachine can hold: a value type whose moves cannot throw, since the machine
/// moves a state out of the way after a visit, where an exception has nowhere to go.
template <class State>
concept MachineState = std::is_object_v<State> && std::is_nothrow_move_constructible_v<State> &&
                       std::is_nothrow_move_assignable_v<State>;

/// One current state out of a closed set of state types, with hooks on a change of state and
/// data that a state keeps from one visit to the next.
///
/// Each state is a type of the application that holds the data of one visit, so a change of
/// state starts that data afresh. The current state is read through visit(), is() and
/// get_if(). A machine holds its states by value; a copy is a second machine that goes on
/// independently; one made during a visit holds the current state. Never move a machine during
/// a visit of it: that moves the state the visit runs on.
///
/// **Memory.** A state may declare a `Memory` (see StateWithMemory): data that outlives a
/// visit, such as a search that failed and need not be repeated. The machine keeps one
/// `memory_of<State>` per state type. Entering a state moves its kept memory into the new
/// state object, replacing the memory it was built with; leaving it moves the memory back.
/// The first state, from the constructor, keeps the memory it was built with.
///
/// **Hooks.** change() calls `on_exit` on the state it leaves and `on_enter` on the state it
/// enters, each when the state declares it, with the context passed to change() when the hook
/// takes one and without arguments otherwise. A hook that takes a context of another type
/// fails to compile. The constructor calls no hook. A hook may not change the state: that
/// throws std::logic_error.
///
/// **A change during a visit.** A state's own code may change the state while visit() runs it,
/// as a decision does. The change takes effect at once: hooks run, and is(), index(), get_if()
/// and a nested visit() see the new state. The state object the visit runs on stays alive,
/// with its memory already handed on, until that visit returns; only then is it destroyed. A
/// reference into it that the visit returns is then dangling.
template <MachineState... States>
    requires(sizeof...(States) > 0 && detail::distinct<States...>)
class StateMachine {
  public:
    /// The number of state types.
    static constexpr std::size_t size = sizeof...(States);
    /// The position of `State` in `States`, as index() reports it.
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    static constexpr std::size_t index_of = detail::index_in<State, States...>();

    /// The first state type, default-constructed, as the current state.
    StateMachine()
        requires std::default_initializable<std::tuple_element_t<0, std::tuple<States...>>>
    = default;
    /// `initial` as the current state; it keeps the memory it holds.
    template <class Initial>
        requires(detail::count_of<Initial, States...> == 1)
    explicit StateMachine(Initial initial) : state_(std::in_place_type<Initial>, std::move(initial)) {}

    /// Leaves the current state and enters a `Next` built from `args`.
    ///
    /// In order: builds the new state, calls the current state's `on_exit`, moves the current
    /// state's memory to the machine and the machine's memory of `Next` into the new state,
    /// makes the new state current and calls its `on_enter`. A change to the type of the
    /// current state is a new visit of it, with both hooks. Returns the new state.
    ///
    /// When building `Next` or the exit hook throws, nothing changed. When the enter hook
    /// throws, the machine is in `Next`. Throws std::logic_error, before changing anything,
    /// when called from a hook.
    template <class Next, class Context, class... Args>
        requires(detail::count_of<Next, States...> == 1) && std::constructible_from<Next, Args...>
    Next &change(Context &context, Args &&...args) {
        if (changing_)
            throw std::logic_error("kinetra::StateMachine: a hook changed the state");
        Next next(std::forward<Args>(args)...);
        const ChangeScope scope{changing_};
        std::visit([&](auto &leaving) { exit_hook(leaving, context); }, active());
        std::visit([&](auto &leaving) { keep_memory(leaving); }, active());
        give_memory(next);
        Next &entered = install<Next>(std::move(next));
        enter_hook(entered, context);
        return entered;
    }

    /// Calls `visitor` with the current state and returns what it returns.
    template <class Visitor> decltype(auto) visit(Visitor &&visitor) {
        const VisitScope scope{*this};
        return std::visit(std::forward<Visitor>(visitor), active());
    }
    /// Calls `visitor` with the current state, read-only, and returns what it returns.
    template <class Visitor> decltype(auto) visit(Visitor &&visitor) const {
        const VisitScope scope{*this};
        return std::visit(std::forward<Visitor>(visitor), active());
    }

    /// Whether the current state is a `State`.
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    bool is() const {
        return std::holds_alternative<State>(active());
    }
    /// The position of the current state's type in `States`.
    std::size_t index() const { return active().index(); }
    /// The current state when it is a `State`, else null.
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    State *get_if() {
        return std::get_if<State>(&active());
    }
    /// The current state when it is a `State`, else null.
    template <class State>
        requires(detail::count_of<State, States...> == 1)
    const State *get_if() const {
        return std::get_if<State>(&active());
    }

    /// The memory of `State`: the current state's own when it is a `State`, else the one the
    /// machine keeps for its next visit. Writing to it while `State` is not current changes
    /// what its next visit starts with.
    template <StateWithMemory State>
        requires(detail::count_of<State, States...> == 1)
    typename State::Memory &memory() {
        if (auto *state = get_if<State>())
            return state->memory;
        return std::get<index_of<State>>(memories_);
    }
    /// The memory of `State`, read-only; see the non-const overload.
    template <StateWithMemory State>
        requires(detail::count_of<State, States...> == 1)
    const typename State::Memory &memory() const {
        if (const auto *state = get_if<State>())
            return state->memory;
        return std::get<index_of<State>>(memories_);
    }

  private:
    using Variant = std::variant<States...>;

    /// A depth that a copy does not take over: a copy made during a visit is not visited.
    struct Depth {
        int value = 0;
        Depth() = default;
        Depth(const Depth &) noexcept {}
        Depth &operator=(const Depth &) noexcept { return *this; }
    };

    /// Marks a visit; when the outermost visit ends, a state entered during it replaces the
    /// one it ran on, which is only then destroyed.
    struct VisitScope {
        const StateMachine &machine;
        explicit VisitScope(const StateMachine &owner) : machine(owner) { ++machine.visits_.value; }
        ~VisitScope() {
            // A state is entered during a visit only through a non-const path to the machine,
            // so a machine with entered states is not a const object.
            if (--machine.visits_.value == 0 && !machine.entered_.empty())
                const_cast<StateMachine &>(machine).settle();
        }
        VisitScope(const VisitScope &) = delete;
        VisitScope &operator=(const VisitScope &) = delete;
    };

    /// Marks a change, so a hook that changes the state is caught.
    struct ChangeScope {
        bool &changing;
        explicit ChangeScope(bool &flag) : changing(flag) { changing = true; }
        ~ChangeScope() { changing = false; }
        ChangeScope(const ChangeScope &) = delete;
        ChangeScope &operator=(const ChangeScope &) = delete;
    };

    Variant &active() { return entered_.empty() ? state_ : entered_.back(); }
    const Variant &active() const { return entered_.empty() ? state_ : entered_.back(); }

    /// Makes `next` current. During a visit it is appended, so the state objects that visits
    /// still run on keep their address; a std::list never moves its elements.
    template <class Next> Next &install(Next &&next) {
        static_assert(!std::is_reference_v<Next>);
        if (visits_.value > 0)
            return std::get<Next>(entered_.emplace_back(std::in_place_type<Next>, std::move(next)));
        entered_.clear();
        return state_.template emplace<Next>(std::move(next));
    }

    /// After the outermost visit: the last state entered during it becomes the stored one.
    void settle() noexcept {
        state_ = std::move(entered_.back());
        entered_.clear();
    }

    template <class State> void keep_memory(State &state) {
        if constexpr (StateWithMemory<State>)
            std::get<index_of<State>>(memories_) = std::move(state.memory);
    }
    template <class State> void give_memory(State &state) {
        if constexpr (StateWithMemory<State>)
            state.memory = std::move(std::get<index_of<State>>(memories_));
    }

    template <class State, class Context> static void enter_hook(State &state, Context &context) {
        if constexpr (requires { state.on_enter(context); })
            state.on_enter(context);
        else if constexpr (requires { state.on_enter(); })
            state.on_enter();
        else
            static_assert(
                !requires { &State::on_enter; },
                "kinetra::StateMachine: on_enter must take the context passed to change(), or nothing");
    }
    template <class State, class Context> static void exit_hook(State &state, Context &context) {
        if constexpr (requires { state.on_exit(context); })
            state.on_exit(context);
        else if constexpr (requires { state.on_exit(); })
            state.on_exit();
        else
            static_assert(
                !requires { &State::on_exit; },
                "kinetra::StateMachine: on_exit must take the context passed to change(), or nothing");
    }

    Variant state_;
    /// States entered during the visit in progress, the last one current; empty otherwise.
    std::list<Variant> entered_;
    std::tuple<memory_of<States>...> memories_;
    mutable Depth visits_;
    bool changing_ = false;
};

} // namespace kinetra
