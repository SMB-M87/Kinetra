#include <kinetra/network/mqtt_memory.h>

#include <doctest/doctest.h>

#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

using namespace kinetra::mqtt;
using Messages = std::vector<Message>;

TEST_CASE("a message in memory reaches who subscribed to its topic, once, at the next poll") {
    MemoryBus bus;
    MemoryMessenger plant(bus);
    MemoryMessenger bidder(bus);
    MemoryMessenger deaf(bus);
    bidder.subscribe("job/+/open");
    bidder.subscribe("job/#");
    plant.subscribe("job/+/bid/+");

    CHECK(plant.publish({"job/1/open", "station 4", false}));
    CHECK(bidder.publish({"job/1/bid/7", "2.8", false}));
    CHECK(bidder.poll({}) == Messages{{"job/1/open", "station 4", false}, {"job/1/bid/7", "2.8", false}});
    CHECK(bidder.poll({}).empty());
    CHECK(plant.poll({}) == Messages{{"job/1/bid/7", "2.8", false}});
    CHECK(deaf.poll({}).empty());

    bidder.unsubscribe("job/#");
    bidder.unsubscribe("job/+/open");
    plant.publish({"job/2/open", "", false});
    CHECK(bidder.poll({}).empty());
}

TEST_CASE("a retained message in memory waits for later subscribers until an empty one clears it") {
    MemoryBus bus;
    MemoryMessenger plant(bus);
    MemoryMessenger viewer(bus);
    viewer.subscribe("live/#");
    plant.publish({"live/a", "1", true});
    plant.publish({"live/a", "2", true});
    CHECK(viewer.poll({}) == Messages{{"live/a", "1", false}, {"live/a", "2", false}});
    CHECK(bus.retained("live/a") == std::optional<std::string>("2"));

    MemoryMessenger late(bus);
    late.subscribe("live/+");
    late.subscribe("live/+");
    CHECK(late.poll({}) == Messages{{"live/a", "2", true}});

    plant.publish({"live/a", "", true});
    CHECK(bus.retained("live/a") == std::nullopt);
    CHECK(late.poll({}) == Messages{{"live/a", "", false}});
}

TEST_CASE("a dropped connection in memory sends the last will and comes back with its subscriptions") {
    MemoryBus bus;
    MemoryMessenger viewer(bus);
    viewer.subscribe("#");
    {
        MemoryMessenger plant(bus, Message{"status", "gone", true});
        CHECK(plant.connected());
        CHECK(plant.connections() == 1);
        plant.subscribe("news");
        plant.publish({"news", "lost with the connection", false});
        plant.drop();
        plant.drop();
        CHECK_FALSE(plant.connected());
        CHECK_FALSE(plant.publish({"status", "online", true}));
        CHECK(bus.retained("status") == std::optional<std::string>("gone"));
        viewer.publish({"news", "missed", false});
        CHECK(plant.poll({}).empty());

        viewer.publish({"news", "kept", true});
        plant.restore();
        CHECK(plant.connections() == 2);
        CHECK(plant.poll({}) == Messages{{"news", "kept", true}});
        plant.publish({"status", "online", true});
        viewer.poll({});
    }
    CHECK(viewer.poll({}) == Messages{{"status", "gone", false}});
}

TEST_CASE("topics in memory are held to the same rules as on the network") {
    MemoryBus bus;
    MemoryMessenger plant(bus);
    CHECK_THROWS_AS(plant.publish({"a/+", "", false}), std::invalid_argument);
    CHECK_THROWS_AS(plant.subscribe("a#"), std::invalid_argument);
    CHECK_THROWS_AS(MemoryMessenger(bus, Message{"", "", false}), std::invalid_argument);
    CHECK(plant.publish({"a", "", false}));
}

TEST_CASE("a message in memory that is not retained leaves the retained one alone, also when it is empty") {
    MemoryBus bus;
    MemoryMessenger plant(bus);
    CHECK(plant.publish({"live/a", "kept", true}));
    CHECK(plant.publish({"live/a", "passing", false}));
    CHECK(plant.publish({"live/a", "", false}));
    CHECK(bus.retained("live/a") == std::optional<std::string>("kept"));
    CHECK(bus.retained("live") == std::nullopt);
}

TEST_CASE("a messenger in memory hears itself, and hears retained messages again when it subscribes anew") {
    MemoryBus bus;
    MemoryMessenger plant(bus);
    plant.subscribe("live/#");
    plant.publish({"live/a", "1", true});
    CHECK(plant.poll({}) == Messages{{"live/a", "1", false}});
    plant.unsubscribe("live/#");
    plant.publish({"live/b", "2", true});
    plant.subscribe("live/#");
    CHECK(plant.poll({}) == Messages{{"live/a", "1", true}, {"live/b", "2", true}});
}

TEST_CASE("a last will in memory that is not retained reaches only who listens at that moment") {
    MemoryBus bus;
    MemoryMessenger viewer(bus);
    viewer.subscribe("status");
    {
        MemoryMessenger plant(bus, Message{"status", "gone", false});
        plant.drop();
        CHECK(viewer.poll({}) == Messages{{"status", "gone", false}});
        plant.restore();
        plant.drop();
        CHECK(viewer.poll({}) == Messages{{"status", "gone", false}});
    }
    CHECK(viewer.poll({}).empty());
    CHECK(bus.retained("status") == std::nullopt);
}
