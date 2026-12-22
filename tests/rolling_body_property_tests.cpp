#include "rolling_corners.h"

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

TEST_CASE("fourteen hundred random rides over the side of a slope neither enter it nor stand still") {
    for (const unsigned seed : {4u, 9u})
        for (const float help : {0.f, 1.f})
            CHECK(rolling_corners::straddling_rides(rolling_corners::slope_beside_a_field(),
                                                    rolling_corners::slope, seed, 350, help) > 17);
}

TEST_CASE("six hundred random rides over the side of a ledge neither enter it nor stand still") {
    for (const float help : {0.f, 1.f})
        CHECK(rolling_corners::straddling_rides(rolling_corners::low_ledge_beside_a_high_one(),
                                                rolling_corners::low_ledge, 4, 300, help) > 15);
}
