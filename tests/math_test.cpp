#include <gtest/gtest.h>
#include "starter/math.hpp"

TEST(MathTest, AddsIntegers) {
    EXPECT_EQ(starter::add(20, 22), 42);
    EXPECT_EQ(starter::add(-5, 5), 0);
}
