#include "queries.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::queries;

TEST(QueriesTest, LineDistanceToPointCheck) {
    Point2D p{30., 30.};

    {
        Line l{{10., 10.}, {50., 10.}};
        auto actual = 20.;
        auto expected = DistanceToPoint(l, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Line l{{50., 10.}, {100., 10.}};
        auto actual = std::sqrt(800);
        auto expected = DistanceToPoint(l, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Line l{{20., 30.}, {40., 30.}};
        auto actual = 0.;
        auto expected = DistanceToPoint(l, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }
}

TEST(QueriesTest, CircleDistanceToPointCheck) {
    Point2D p{30., 30.};

    {
        Circle c{{30., 30.}, 10.};
        auto actual = 0.;
        auto expected = DistanceToPoint(c, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Circle c{{25., 25.}, 10.};
        auto actual = 0.;
        auto expected = DistanceToPoint(c, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Circle c{{50., 30.}, 20.};
        auto actual = 0.;
        auto expected = DistanceToPoint(c, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Circle c{{100., 30.}, 20.};
        auto actual = 50.;
        auto expected = DistanceToPoint(c, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }
}

TEST(QueriesTest, RectangleDistanceToPointCheck) {
    Point2D p{30., 30.};

    {
        Rectangle r{{20., 20.}, 20., 20.};
        auto actual = 10.;
        auto expected = DistanceToPoint(r, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Rectangle r{{25., 25.}, 20., 20.};
        auto actual = 5.;
        auto expected = DistanceToPoint(r, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Rectangle r{{30., 20.}, 20., 20};
        auto actual = 0.;
        auto expected = DistanceToPoint(r, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Rectangle r{{50., 20.}, 20., 20};
        auto actual = 20.;
        auto expected = DistanceToPoint(r, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }
}

TEST(QueriesTest, TriangleDistanceToPointCheck) {
    Point2D p{30., 30.};

    {
        Triangle t{{20., 20.}, {20., 40.}, {40., 20.}};
        auto actual = 0.;
        auto expected = DistanceToPoint(t, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Triangle t{{30., 20.}, {30., 50.}, {50., 20.}};
        auto actual = 0.;
        auto expected = DistanceToPoint(t, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Triangle t{{40., 20.}, {40., 50.}, {60., 20.}};
        auto actual = 10.;
        auto expected = DistanceToPoint(t, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }
}

TEST(QueriesTest, PolygonDistanceToPointCheck) {
    Point2D p{0., 20.};

    {
        Polygon poly{{{20., 20.}, {20., 40.}, {40., 20.}}};
        auto actual = 20.;
        auto expected = DistanceToPoint(poly, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        Polygon poly{{{30., 20.}, {30., 50.}, {50., 20.}}};
        auto actual = 30.;
        auto expected = DistanceToPoint(poly, p);
        EXPECT_DOUBLE_EQ(actual, expected);
    }
}

TEST(QueriesTest, GetBoundBoxCheck) {
    {
        auto shape = Circle{{30., 30.}, 10.};
        auto actual = BoundingBox{20., 20., 40., 40.};
        auto expected = GetBoundBox(shape);
        EXPECT_EQ(actual, expected);
    }

    {
        auto shape = Triangle{{30., 30.}, {40., 50.}, {50., 30.}};
        auto actual = BoundingBox{30., 30., 50., 50.};
        auto expected = GetBoundBox(shape);
        EXPECT_EQ(actual, expected);
    }
}

TEST(QueriesTest, GetHeightCheck) {
    {
        auto shape = Circle{{30., 30.}, 10.};
        auto actual = 40.;
        auto expected = GetHeight(shape);
        EXPECT_DOUBLE_EQ(actual, expected);
    }

    {
        auto shape = Triangle{{30., 30.}, {40., 50.}, {50., 30.}};
        auto actual = 50.;
        auto expected = GetHeight(shape);
        EXPECT_DOUBLE_EQ(actual, expected);
    }
}

TEST(QueriesTest, BoundingBoxesOverlapCheck) {
    Circle c{{30., 30.}, 10.};

    {
        auto shape = Circle{{40, 30.}, 10.};
        EXPECT_TRUE(BoundingBoxesOverlap(shape, c));
    }

    {
        auto shape = Circle{{50., 30.}, 10.};
        EXPECT_TRUE(BoundingBoxesOverlap(shape, c));
    }

    {
        auto shape = Circle{{60., 30.}, 10.};
        EXPECT_FALSE(BoundingBoxesOverlap(shape, c));
    }
}
