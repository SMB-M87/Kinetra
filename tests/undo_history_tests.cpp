#include <kinetra/simulation/undo_history.h>

#include <doctest/doctest.h>

#include <cstddef>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using kinetra::UndoHistory;

namespace {
struct Named {
    const std::string name;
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
