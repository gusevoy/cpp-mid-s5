#include "geometry.hpp"
#include "intersections.hpp"
#include <cstddef>
#include <gtest/gtest.h>
#include <optional>
#include <stdexcept>
#include <variant>
#include <vector>

class ShapesIntersectionsTest
    : public ::testing::TestWithParam<
          std::tuple<geometry::Shape, geometry::Shape, std::optional<std::vector<geometry::Point2D>>>> {};

// clang-format off
INSTANTIATE_TEST_SUITE_P(IntersectionsTest, ShapesIntersectionsTest, testing::Values(
    // line-line
    std::make_tuple(
        geometry::Line{{0,0},{0,0}},
        geometry::Line{{1,1},{1,1}},
        std::nullopt
    ),
    std::make_tuple(
        geometry::Line{{0,0},{4,4}},
        geometry::Line{{0,4},{4,0}},
        std::vector<geometry::Point2D>{
            geometry::Point2D{2,2}
        }
    ),
    std::make_tuple(
        geometry::Line{{0,0},{4,0}},
        geometry::Line{{0,1},{4,1}},
        std::nullopt
    ),
    std::make_tuple(
        geometry::Line{{0,0},{0,1}},
        geometry::Line{{-1,0},{2,2}},
        std::vector<geometry::Point2D>{
            geometry::Point2D{0, 2.0/3}
        }
    ),
    std::make_tuple(
        geometry::Line{{0,0},{3,0}},
        geometry::Circle{{2,-2},2},
        std::vector<geometry::Point2D>{
            geometry::Point2D{2,0}
        }
    ),
    // line-circle
    std::make_tuple(
        geometry::Line{{0,0},{0,0}},
        geometry::Circle{{1,1},0},
        std::nullopt
    ),
    std::make_tuple(
        geometry::Line{{0,0},{-3,0}},
        geometry::Circle{{-2,-2},2},
        std::vector<geometry::Point2D>{
            geometry::Point2D{-2,0}
        }
    ),
    std::make_tuple(
        geometry::Circle{{-2,-2},2},
        geometry::Line{{0,0},{-3,0}},
        std::vector<geometry::Point2D>{
            geometry::Point2D{-2,0}
        }
    ),
    std::make_tuple(
        geometry::Line{{0,0},{3,0}},
        geometry::Circle{{2,-2},1},
        std::nullopt
    ),
    std::make_tuple(
        geometry::Line{{0,0},{5,0}},
        geometry::Circle{{2,-2},3},
        std::vector<geometry::Point2D>{
            geometry::Point2D{4.23606797749979,0}
        }
    ),
    std::make_tuple(
        geometry::Line{{-5,0},{5,0}},
        geometry::Circle{{2,-2},3},
        std::vector<geometry::Point2D>{
            geometry::Point2D{-0.23606797749979,0},
            geometry::Point2D{4.23606797749979,0}
        }
    ),
    // circle-circle
    std::make_tuple(
        geometry::Circle{{2,0},1},
        geometry::Circle{{-2,0},1},
        std::nullopt
    ),
    std::make_tuple(
        geometry::Circle{{2,0},2},
        geometry::Circle{{-2,0},2},
        std::vector<geometry::Point2D>{
            geometry::Point2D{0,0}
        }
    ),
    std::make_tuple(
        geometry::Circle{{2,0},3},
        geometry::Circle{{-2,1},3},
        std::vector<geometry::Point2D>{
            geometry::Point2D{-0.528594139870924,-1.614376559483698},
            geometry::Point2D{0.528594139870924,2.614376559483698}
        }
    ),
    std::make_tuple(
        geometry::Circle{{2,0},1},
        geometry::Circle{{2,0},2},
        std::nullopt
    ),
    std::make_tuple(
        geometry::Circle{{1,0},1},
        geometry::Circle{{0,0},2},
        std::vector<geometry::Point2D>{
            geometry::Point2D{2,0}
        }
    )
));
// clang-format on

TEST_P(ShapesIntersectionsTest, CheckIntersection) {
    const auto &[shape1, shape2, expected] = GetParam();
    auto result = std::visit(geometry::intersections::IntersectionVisitor{}, shape1, shape2);

    if (expected.has_value()) {
        ASSERT_TRUE(result.has_value());
        EXPECT_EQ(expected->size(), result.value().size());
        for (const auto expected_intersection : expected.value()) {
            bool have_point = false;
            for (const auto result_intersection : result.value()) {
                if (expected_intersection.is_near(result_intersection)) {
                    have_point = true;
                    break;
                }
            }
            EXPECT_TRUE(have_point);
        }
    } else {
        EXPECT_FALSE(result.has_value());
    }
}

TEST(IntersectionsTest, CheckShapesPairs) {
    EXPECT_THROW(auto result = std::visit(geometry::intersections::IntersectionVisitor{},
                                          geometry::Shape{geometry::Line{{0, 1}, {0, -1}}},
                                          geometry::Shape{geometry::Triangle{{0, 1}, {0, -1}, {1, 0}}}),
                 std::logic_error);
}