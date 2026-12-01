// Contract tests for kinetra::EventLog (include/kinetra/simulation/events.h) and
// kinetra::ContactTracker (include/kinetra/simulation/contacts.h).
#include <kinetra/simulation/contacts.h>
#include <kinetra/simulation/events.h>

#include <doctest/doctest.h>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
#include <random>
#include <span>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using kinetra::ContactPair;
using kinetra::ContactTracker;
using kinetra::EventLog;

namespace {
/// An application's event: what happened in which tick.
struct Event {
    int tick{};
    std::string what;
    friend bool operator==(const Event &, const Event &) = default;
};

using Pairs = std::vector<ContactPair>;

Pairs list(std::span<const ContactPair> pairs) {
    return {pairs.begin(), pairs.end()};
}

/// The contacts of a tick as i4sim finds them before this tracker: a pair started when a
/// sorted search of the previous tick's pairs does not find it. The reference the tracker's
/// started() is compared with.
struct SortedSearch {
    Pairs previous;
    Pairs started(const Pairs &current) const {
        Pairs found;
        for (const auto &pair : current)
            if (!std::binary_search(previous.begin(), previous.end(), pair))
                found.push_back(pair);
        return found;
    }
};
} // namespace

TEST_CASE("an event log records from the start, in the order of add") {
    EventLog<Event> log;
    CHECK(log.recording());
    CHECK(log.empty());
    log.add({1, "contact"});
    log.add({1, "stall"});
    log.add({2, "contact"});
    REQUIRE(log.size() == 3);
    CHECK(log.events()[0] == Event{1, "contact"});
    CHECK(log.events()[1] == Event{1, "stall"});
    CHECK(log.events()[2] == Event{2, "contact"});
}

TEST_CASE("a stopped event log ignores new events and keeps the old ones until it starts") {
    EventLog<Event> log;
    log.add({1, "kept"});
    log.stop();
    CHECK_FALSE(log.recording());
    log.add({2, "ignored"});
    CHECK(log.size() == 1);
    log.start();
    log.add({3, "after"});
    REQUIRE(log.size() == 2);
    CHECK(log.events()[1].what == "after");
}

TEST_CASE("add_from builds an event only while the log records") {
    EventLog<Event> log;
    int built = 0;
    auto make = [&] {
        ++built;
        return Event{built, "built"};
    };
    log.add_from(make);
    log.stop();
    log.add_from(make);
    CHECK(built == 1);
    log.start();
    log.add_from(make);
    CHECK(built == 2);
    REQUIRE(log.size() == 2);
    CHECK(log.events()[1].tick == 2);

    CHECK_THROWS_AS(log.add_from([]() -> Event { throw std::runtime_error("no event"); }),
                    std::runtime_error);
    CHECK(log.size() == 2);
}

TEST_CASE("clear empties an event log and keeps whether it records") {
    EventLog<Event> log;
    log.add({1, "a"});
    log.stop();
    log.clear();
    CHECK(log.empty());
    CHECK_FALSE(log.recording());
    log.start();
    log.clear();
    log.add({2, "b"});
    CHECK(log.size() == 1);
}

TEST_CASE("an event log holds events that can only move") {
    EventLog<std::unique_ptr<int>> log;
    log.add(std::make_unique<int>(4));
    log.add_from([] { return std::make_unique<int>(5); });
    REQUIRE(log.size() == 2);
    CHECK(*log.events()[0] == 4);
    CHECK(*log.events()[1] == 5);
}

TEST_CASE("the first update reports every pair as started and none as ended") {
    ContactTracker contacts;
    const Pairs tick{{0, 1}, {2, 5}};
    contacts.update(tick);
    CHECK(list(contacts.touching()) == tick);
    CHECK(list(contacts.started()) == tick);
    CHECK(contacts.ended().empty());
}

TEST_CASE("a contact that goes on starts once, and one that stops ends once") {
    ContactTracker contacts;
    contacts.update(Pairs{{0, 1}, {2, 5}});
    contacts.update(Pairs{{0, 1}, {2, 5}});
    CHECK(contacts.started().empty());
    CHECK(contacts.ended().empty());

    contacts.update(Pairs{{0, 1}, {3, 4}});
    CHECK(list(contacts.started()) == Pairs{{3, 4}});
    CHECK(list(contacts.ended()) == Pairs{{2, 5}});

    contacts.update(Pairs{{0, 1}, {3, 4}});
    CHECK(contacts.started().empty());
    CHECK(contacts.ended().empty());

    contacts.update(Pairs{});
    CHECK(contacts.touching().empty());
    CHECK(list(contacts.ended()) == Pairs{{0, 1}, {3, 4}});
}

TEST_CASE("a pair and its reverse are one contact, reported in ascending order") {
    ContactTracker contacts;
    contacts.update(Pairs{{5, 2}, {1, 0}});
    CHECK(list(contacts.touching()) == Pairs{{0, 1}, {2, 5}});
    CHECK(list(contacts.started()) == Pairs{{0, 1}, {2, 5}});
    contacts.update(Pairs{{2, 5}, {0, 1}});
    CHECK(contacts.started().empty());
    CHECK(contacts.ended().empty());
    CHECK(contacts.touching(5, 2));
    CHECK(contacts.touching(2, 5));
    CHECK_FALSE(contacts.touching(1, 2));
}

TEST_CASE("a pair listed twice in one tick counts once") {
    ContactTracker contacts;
    contacts.update(Pairs{{3, 4}, {0, 1}, {4, 3}, {0, 1}});
    CHECK(list(contacts.touching()) == Pairs{{0, 1}, {3, 4}});
    CHECK(list(contacts.started()) == Pairs{{0, 1}, {3, 4}});
    contacts.update(Pairs{{3, 4}});
    CHECK(list(contacts.ended()) == Pairs{{0, 1}});
}

TEST_CASE("a pair of an id with itself is rejected before anything changes") {
    ContactTracker contacts;
    contacts.update(Pairs{{0, 1}});
    CHECK_THROWS_AS(contacts.update(Pairs{{2, 3}, {4, 4}}), std::invalid_argument);
    CHECK(list(contacts.touching()) == Pairs{{0, 1}});
    CHECK(list(contacts.started()) == Pairs{{0, 1}});
    contacts.update(Pairs{{0, 1}});
    CHECK(contacts.started().empty());
}

TEST_CASE("clear forgets every contact without ending it") {
    ContactTracker contacts;
    contacts.update(Pairs{{0, 1}});
    contacts.clear();
    CHECK(contacts.touching().empty());
    CHECK(contacts.started().empty());
    CHECK(contacts.ended().empty());
    CHECK_FALSE(contacts.touching(0, 1));
    contacts.update(Pairs{{0, 1}});
    CHECK(list(contacts.started()) == Pairs{{0, 1}});
    CHECK(contacts.ended().empty());
}

TEST_CASE("an update from the tracker's own touching pairs continues every contact") {
    ContactTracker contacts;
    contacts.update(Pairs{{0, 1}, {1, 2}});
    contacts.update(contacts.touching());
    CHECK(list(contacts.touching()) == Pairs{{0, 1}, {1, 2}});
    CHECK(contacts.started().empty());
    CHECK(contacts.ended().empty());
}

TEST_CASE("started pairs match i4sim's sorted search over a seeded run, in any input order") {
    // Movers 0..9 against each other and against borders numbered from 10, as i4sim numbers
    // them; each tick a random subset of pairs touches.
    constexpr std::size_t movers = 10;
    constexpr std::size_t borders = 6;
    Pairs every;
    for (std::size_t a = 0; a < movers; ++a)
        for (std::size_t b = a + 1; b < movers + borders; ++b)
            every.push_back({a, b});
    std::mt19937 random(31);
    ContactTracker sorted_input;
    ContactTracker shuffled_input;
    SortedSearch reference;
    std::size_t started_total = 0;
    for (int tick = 0; tick < 200; ++tick) {
        Pairs current;
        for (const auto &pair : every)
            if (random() % 8 == 0)
                current.push_back(pair);
        Pairs shuffled = current;
        std::shuffle(shuffled.begin(), shuffled.end(), random);
        for (auto &pair : shuffled)
            if (random() % 2 == 0)
                std::swap(pair.first, pair.second);

        const Pairs expected_started = reference.started(current);
        Pairs expected_ended;
        std::set_difference(reference.previous.begin(), reference.previous.end(), current.begin(),
                            current.end(), std::back_inserter(expected_ended));
        sorted_input.update(current);
        shuffled_input.update(shuffled);
        CHECK(list(sorted_input.started()) == expected_started);
        CHECK(list(sorted_input.ended()) == expected_ended);
        CHECK(list(shuffled_input.started()) == expected_started);
        CHECK(list(shuffled_input.ended()) == expected_ended);
        CHECK(list(shuffled_input.touching()) == current);
        started_total += expected_started.size();
        reference.previous = current;
    }
    // The run has contacts that start, go on and end.
    CHECK(started_total > 200);
}
