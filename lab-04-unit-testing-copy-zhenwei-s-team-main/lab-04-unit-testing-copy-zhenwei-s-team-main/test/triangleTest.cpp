#include "gtest/gtest.h"
#include "../include/Triangle.h"
using shapes::Triangle;

//Correct inital test
//TEST(TriangleTests, testPerimeter) {
//    Triangle *aTriangle = new Triangle(3,3,3);
//    EXPECT_EQ (aTriangle->getPerimeter(),9);
//}

//3 tests for perimeter, area, kind. Meant to be failed
TEST(TriangleTests, testPerimeter) {
  Triangle *aTriangle = new Triangle(3, 2, 3);
  EXPECT_EQ(aTriangle->getPerimeter(), 8);
}

TEST(TriangleTests, testArea) {
  Triangle *aTriangle = new Triangle(10, 8, 6);
  EXPECT_DOUBLE_EQ(aTriangle->getArea(), 6.0);
}

TEST(TriangleTests, testKind) {
  Triangle *aTriangle = new Triangle(3, 3, 3);
  EXPECT_EQ(aTriangle->getKind(), Triangle::Kind::EQUILATERAL);
}

//Expect death test
TEST(TriangleTests, testDeath) {
  EXPECT_DEATH({Triangle tria(1, 2, 3);}, "Invalid, the first two sides should adds to be larger than 3rd side.");
}

//3 other tests that are meant to be passed
TEST(TriangleTests, passedTestPerimeter) {
  Triangle aTriangle(5, 5, 5);
  EXPECT_EQ(aTriangle.getPerimeter(), 15);
}

TEST(TriangleTests, passedTestArea) {
  Triangle aTriangle(6, 5, 5);
  EXPECT_DOUBLE_EQ(aTriangle.getArea(), 12.0); 
}

TEST(TriangleTests, passedTestKind) {
  Triangle aTriangle(7, 5, 3);
  EXPECT_EQ(aTriangle.getKind(), Triangle::Kind::SCALENE);
}

//End
