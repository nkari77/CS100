#include "gtest/gtest.h"
#include "../include/Hailstone.h"
using sequence::satisfiesHailstone;

TEST(HailstoneTests, satisfiesHailstoneSingleZero) {
    EXPECT_FALSE(satisfiesHailstone(0));
}

TEST(HailstoneTests, satisfiesHailstoneSingleOne) {
    EXPECT_TRUE(satisfiesHailstone(1));
}

TEST(HailstoneTests, SatisfiesHailstoneWithOdd) {
    EXPECT_TRUE(satisfiesHailstone(3));
    EXPECT_TRUE(satisfiesHailstone(5));
    EXPECT_TRUE(satisfiesHailstone(7));
    EXPECT_TRUE(satisfiesHailstone(9));
}

TEST(HailstoneTests, SatisfiesHailstoneWithEven) {
    EXPECT_TRUE(satisfiesHailstone(2));
    EXPECT_TRUE(satisfiesHailstone(4));
    EXPECT_TRUE(satisfiesHailstone(6));
    EXPECT_TRUE(satisfiesHailstone(9));
}

//End

