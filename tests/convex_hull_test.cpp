#include "convex_hull.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::convex_hull;

TEST(ConvexHullTest, GrahamScanCheck) {
    std::vector<Point2D> points = {{50., 100.}, {55., 50.}, {100., 0.}, {50., 45.}, {0., 0.}, {45., 50.}};

    auto actual = std::vector<Point2D>{{0., 0.}, {100., 0.}, {50., 100.}};
    auto expected = GrahamScan(points);
    EXPECT_EQ(actual, expected);

    std::vector<Point2D> points2 = {{50., 0.}, {55., 50.}};
    EXPECT_ANY_THROW(auto result = GrahamScan((points2)));
}
