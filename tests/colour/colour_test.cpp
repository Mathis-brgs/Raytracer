#include <catch2/catch_test_macros.hpp>

#include "colour/colour.hpp"
#include "test_helpers.hpp"

TEST_CASE("red is 1, 0, 0", "[colour]") {
    requireColourEqual(Colour(1, 0, 0), 1, 0, 0);
}

TEST_CASE("green is 0, 1, 0", "[colour]") {
    requireColourEqual(Colour(0, 1, 0), 0, 1, 0);
}

TEST_CASE("blue is 0, 0, 1", "[colour]") {
    requireColourEqual(Colour(0, 0, 1), 0, 0, 1);
}

// A mirror adds the colour it reflects to its own: channel by channel.
TEST_CASE("two colours add channel by channel", "[colour]") {
    requireColourEqual(Colour(0.1, 0.2, 0.3) + Colour(0.4, 0.5, 0.6), 0.5, 0.7, 0.9);
}

// Not clamped: RFC part 02 clamps only the final pixel.
TEST_CASE("a sum of colours can go above 1", "[colour]") {
    requireColourEqual(Colour(0.8, 0, 0) + Colour(0.5, 0, 0), 1.3, 0, 0);
}

TEST_CASE("a colour times a number scales each channel", "[colour]") {
    requireColourEqual(Colour(0.2, 0.4, 0.6) * 0.5, 0.1, 0.2, 0.3);
}
