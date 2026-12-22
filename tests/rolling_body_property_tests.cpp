#include "rolling_rides.h"

using namespace rolling_rides;

TEST_CASE("ten thousand random rides stay finite and outside the concrete, first quarter") {
    CHECK(ride_at_random(61, 2500, 120).slides > 100);
}

TEST_CASE("ten thousand random rides stay finite and outside the concrete, second quarter") {
    CHECK(ride_at_random(62, 2500, 120).slides > 100);
}

TEST_CASE("ten thousand random rides stay finite and outside the concrete, third quarter") {
    CHECK(ride_at_random(63, 2500, 120).slides > 100);
}

TEST_CASE("ten thousand random rides stay finite and outside the concrete, fourth quarter") {
    CHECK(ride_at_random(64, 2500, 120).slides > 100);
}

TEST_CASE("random rides that bring a lifted axle down stay finite and outside the concrete") {
    CHECK(ride_at_random(65, 2500, 120, 1000).slides > 100);
}

TEST_CASE("random rides with a strong landing help stay finite and outside the concrete") {
    CHECK(ride_at_random(66, 2500, 120, 1000, 500.f).slides > 100);
}
