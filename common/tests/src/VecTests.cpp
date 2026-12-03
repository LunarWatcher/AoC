#include "common/math/Vec.hpp"
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>

TEST_CASE("Normalisation (Vec2d)") {
    SECTION("It should normalise") {
        common::Vec2d unit(1, 1), big(12345, 12345);

        INFO(big.div().x << "," << big.div().y);
        REQUIRE(big.div() == unit.div());
    }
    SECTION("It should deal with signs") {

        common::Vec2d unit(-1, 1), big(-12345, 12345);

        INFO(big.div().x << "," << big.div().y);
        REQUIRE(big.div() == unit.div());

        common::Vec2d a(1, -1);
        REQUIRE(
            unit.div() != a.div()
        );
        REQUIRE(unit.div().x == -a.div().x);
        REQUIRE(unit.div().y == -a.div().y);
    }
}

TEST_CASE("Manhatten", "[Vec2]") {
    REQUIRE(
        common::Vec2 { 2, 0 }.manhatten(
            common::Vec2 { 0, 3 }
        )
        ==
        5
    );
    REQUIRE(
        common::Vec2 { 0, 0 }.manhatten(
            common::Vec2 { 3, 3 }
        )
        ==
        6
    );
}

TEST_CASE("Euclidean", "[Vec2]") {
    REQUIRE(
        common::Vec2 { 0, 0 }.euclidiean({3, 3})
        ==
        4
    );
}

TEST_CASE("Euclidean", "[Vec2d]") {
    REQUIRE_THAT(
        (common::Vec2d { 0, 0 }.euclidiean({3, 3})),
        Catch::Matchers::WithinAbs(4.24264068711928477, 0.001)
    );
}
