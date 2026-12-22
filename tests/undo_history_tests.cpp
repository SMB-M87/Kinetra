#include <kinetra/simulation/undo_history.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <limits>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using kinetra::UndoHistory;

namespace {
struct Named {
    const std::string name;
};

struct Counted {
    std::shared_ptr<int> held;
    int number{};
};

struct Fragile {
    int number{};
    bool breaks{};
    explicit Fragile(int value, bool broken = false) : number(value), breaks(broken) {}
    Fragile(const Fragile &other) : number(other.number), breaks(other.breaks) {
        if (breaks)
            throw std::runtime_error("this value cannot be copied");
    }
};

struct Travelled {
    int *moves;
    explicit Travelled(int &counter) : moves(&counter) {}
    Travelled(Travelled &&other) noexcept : moves(other.moves) { ++*moves; }
};

std::vector<int> undone(UndoHistory<int> history) {
    std::vector<int> values;
    while (history.undo())
        values.push_back(history.current());
    return values;
}

std::vector<int> redone(UndoHistory<int> history) {
    std::vector<int> values;
    while (history.redo())
        values.push_back(history.current());
    return values;
}
}

TEST_CASE("a new history holds its first value and has nothing to undo or redo") {
    UndoHistory<int> history(7, 3);
    CHECK(history.current() == 7);
    CHECK_FALSE(history.can_undo());
    CHECK_FALSE(history.can_redo());
    CHECK_FALSE(history.undo());
    CHECK_FALSE(history.redo());
    CHECK(history.current() == 7);
}

TEST_CASE("undo and redo walk through the recorded values one step at a time") {
    UndoHistory<int> history(0, 5);
    history.record(1);
    history.record(2);
    CHECK(history.current() == 2);
    CHECK(history.can_undo());
    CHECK_FALSE(history.can_redo());

    CHECK(history.undo());
    CHECK(history.current() == 1);
    CHECK((history.can_undo() && history.can_redo()));
    CHECK(history.undo());
    CHECK(history.current() == 0);
    CHECK_FALSE(history.can_undo());
    CHECK_FALSE(history.undo());
    CHECK(history.current() == 0);

    CHECK(history.redo());
    CHECK(history.current() == 1);
    CHECK(history.redo());
    CHECK(history.current() == 2);
    CHECK_FALSE(history.can_redo());
    CHECK_FALSE(history.redo());
    CHECK(history.current() == 2);
}

TEST_CASE("a new record drops the values that were undone") {
    UndoHistory<int> history(0, 5);
    history.record(1);
    history.record(2);
    history.record(3);
    history.undo();
    history.undo();
    history.record(9);
    CHECK(history.current() == 9);
    CHECK_FALSE(history.can_redo());
    CHECK(undone(history) == std::vector{1, 0});
}

TEST_CASE("the bound is the number of undo steps and the oldest value falls off") {
    UndoHistory<int> history(0, 3);
    for (int value = 1; value <= 3; ++value)
        history.record(value);
    CHECK(undone(history) == std::vector{2, 1, 0});
    history.record(4);
    CHECK(undone(history) == std::vector{3, 2, 1});
    for (int value = 5; value <= 100; ++value)
        history.record(value);
    CHECK(history.current() == 100);
    CHECK(undone(history) == std::vector{99, 98, 97});
}

TEST_CASE("undoing at the bound keeps every step for redo, and a record after it loses no old value") {
    UndoHistory<int> history(0, 3);
    for (int value = 1; value <= 4; ++value)
        history.record(value);
    history.undo();
    history.undo();
    CHECK(redone(history) == std::vector{3, 4});
    history.record(8);
    CHECK(undone(history) == std::vector{2, 1});
}

TEST_CASE("a bound of 0 keeps the current value and never undoes") {
    UndoHistory<int> history(0, 0);
    for (int value = 1; value <= 3; ++value) {
        history.record(value);
        CHECK(history.current() == value);
        CHECK_FALSE(history.can_undo());
        CHECK_FALSE(history.can_redo());
        CHECK_FALSE(history.undo());
        CHECK_FALSE(history.redo());
        CHECK(history.current() == value);
    }
    history.clear();
    CHECK(history.current() == 3);
}

TEST_CASE("the largest bound does not wrap around") {
    UndoHistory<int> history(0, std::numeric_limits<std::size_t>::max());
    history.record(1);
    history.record(2);
    CHECK(undone(history) == std::vector{1, 0});
}

TEST_CASE("clear keeps the current value and forgets both sides") {
    UndoHistory<int> history(0, 2);
    history.record(1);
    history.record(2);
    history.undo();
    REQUIRE((history.can_undo() && history.can_redo()));
    history.clear();
    CHECK(history.current() == 1);
    CHECK_FALSE(history.can_undo());
    CHECK_FALSE(history.can_redo());

    for (int value = 5; value <= 7; ++value)
        history.record(value);
    CHECK_MESSAGE((undone(history) == std::vector{6, 5}), "the bound holds after a clear");
}

TEST_CASE("an equal value is a step of its own") {
    UndoHistory<int> history(4, 3);
    history.record(4);
    CHECK(history.can_undo());
    CHECK(history.undo());
    CHECK(history.current() == 4);
    CHECK(history.can_redo());
}

TEST_CASE("the current value can be recorded again from the history itself") {
    UndoHistory<std::string> history("a value too long for the string's own buffer", 1);
    history.record(history.current());
    history.record(history.current());
    CHECK(history.current() == "a value too long for the string's own buffer");
    CHECK(history.undo());
    CHECK(history.current() == "a value too long for the string's own buffer");
}

TEST_CASE("a history of values that only move") {
    UndoHistory<std::unique_ptr<int>> history(std::make_unique<int>(1), 1);
    history.record(std::make_unique<int>(2));
    history.record(std::make_unique<int>(3));
    CHECK(*history.current() == 3);
    CHECK(history.undo());
    CHECK(*history.current() == 2);
    CHECK_FALSE(history.can_undo());
    CHECK(history.redo());
    CHECK(*history.current() == 3);
}

TEST_CASE("a history of values that cannot be assigned or made by default") {
    UndoHistory<Named> history(Named{"first"}, 1);
    history.record(Named{"second"});
    history.record(Named{"third"});
    CHECK(history.undo());
    CHECK(history.current().name == "second");
    history.record(Named{"fourth"});
    CHECK(history.current().name == "fourth");
    CHECK_FALSE(history.can_redo());
}

TEST_CASE("a value that falls off or is dropped is freed at once") {
    const auto watched = std::make_shared<int>(0);
    UndoHistory<std::shared_ptr<int>> history(watched, 1);
    CHECK(watched.use_count() == 2);
    history.record(nullptr);
    history.record(nullptr);
    CHECK_MESSAGE(watched.use_count() == 1, "the oldest value fell off");
    history.record(watched);
    history.undo();
    CHECK(watched.use_count() == 2);
    history.record(nullptr);
    CHECK_MESSAGE(watched.use_count() == 1, "the redo side was dropped");
}

TEST_CASE("a copy of a history goes its own way") {
    UndoHistory<int> history(0, 3);
    history.record(1);
    UndoHistory<int> copy = history;
    copy.undo();
    copy.record(5);
    CHECK(copy.current() == 5);
    CHECK(history.current() == 1);
    CHECK(undone(history) == std::vector{0});
}

TEST_CASE("a long random edit session walks as two plain lists do and holds no value beyond them") {
    for (const std::size_t bound : std::vector<std::size_t>{0, 1, 2, 3, 7}) {
        CAPTURE(bound);
        std::mt19937 random(492);
        const auto held = std::make_shared<int>(0);
        UndoHistory<Counted> history({held, 0}, bound);
        std::vector<int> before, after;
        int now = 0;
        for (int step = 1; step <= 4000; ++step) {
            CAPTURE(step);
            const auto choice = random() % 100;
            if (choice < 40) {
                before.push_back(now);
                if (before.size() > bound)
                    before.erase(before.begin());
                after.clear();
                now = step;
                history.record({held, step});
            } else if (choice < 70) {
                REQUIRE(history.undo() == !before.empty());
                if (!before.empty()) {
                    after.push_back(now);
                    now = before.back();
                    before.pop_back();
                }
            } else if (choice < 98) {
                REQUIRE(history.redo() == !after.empty());
                if (!after.empty()) {
                    before.push_back(now);
                    now = after.back();
                    after.pop_back();
                }
            } else {
                before.clear();
                after.clear();
                history.clear();
            }
            REQUIRE(history.current().number == now);
            REQUIRE(history.can_undo() == !before.empty());
            REQUIRE(history.can_redo() == !after.empty());
            REQUIRE(static_cast<std::size_t>(held.use_count()) == before.size() + after.size() + 2);
        }
    }
}

TEST_CASE("undo and redo move no value") {
    int moves = 0;
    UndoHistory<Travelled> history(Travelled{moves}, 2);
    history.record(Travelled{moves});
    history.record(Travelled{moves});
    const Travelled *latest = &history.current();
    moves = 0;
    CHECK((history.undo() && history.undo()));
    CHECK((history.redo() && history.redo()));
    CHECK(moves == 0);
    CHECK(&history.current() == latest);
}

TEST_CASE("a value that fails to copy into a record changes nothing, the redo side included") {
    UndoHistory<Fragile> history(Fragile{0}, 2);
    history.record(Fragile{1});
    history.record(Fragile{2});
    history.undo();
    const Fragile broken(9, true);
    CHECK_THROWS_AS(history.record(broken), std::runtime_error);
    CHECK(history.current().number == 1);
    CHECK(history.redo());
    CHECK(history.current().number == 2);
    CHECK((history.undo() && history.undo()));
    CHECK(history.current().number == 0);
}

TEST_CASE("a history moves with its steps, and another can take its place with its own bound") {
    UndoHistory<std::unique_ptr<int>> first(std::make_unique<int>(1), 3);
    first.record(std::make_unique<int>(2));
    first.record(std::make_unique<int>(3));
    first.undo();
    UndoHistory<std::unique_ptr<int>> moved = std::move(first);
    CHECK(*moved.current() == 2);
    CHECK((moved.can_undo() && moved.can_redo()));

    moved = UndoHistory<std::unique_ptr<int>>(std::make_unique<int>(10), 1);
    CHECK(*moved.current() == 10);
    CHECK_FALSE(moved.can_undo());
    CHECK_FALSE(moved.can_redo());
    moved.record(std::make_unique<int>(11));
    moved.record(std::make_unique<int>(12));
    CHECK(moved.undo());
    CHECK(*moved.current() == 11);
    CHECK_FALSE(moved.undo());
}
