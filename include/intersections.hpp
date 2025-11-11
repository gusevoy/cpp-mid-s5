#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>
#include <stdexcept>
#include <variant>
#include <vector>

namespace geometry::intersections {

/*
 * Класс для поиска пересечений между двумя фигурами
 *
 * Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
 *    - Line   & Line
 *    - Line   & Circle
 *    - Circle & Circle
 *
 * Для всех остальных требуется выбросить исключение std::logic_error
 */
class IntersectionVisitor {
public:
    /* ваш код здесь */
    std::optional<std::vector<Point2D>> operator()(const Line &l1, const Line &l2) const {
        if (!l1.BoundBox().Overlaps(l2.BoundBox())) {
            return std::nullopt;
        }

        Point2D l1_vector = l1.AsVector();
        Point2D l2_vector = l2.AsVector();

        double determinant = l1_vector.Cross(l2_vector);
        // с определенной точностью считаем линии не пересекающимися, если они коллинеарны
        if (is_zero(determinant)) {
            return std::nullopt;
        }

        Point2D l1_l2_vector = l2.start - l1.start;
        double l1_cross_position = (l1_l2_vector.Cross(l2_vector)) / determinant;
        double l2_cross_position = (l1_l2_vector.Cross(l1_vector)) / determinant;

        // точка пересечения находится не на отрезках
        if (l1_cross_position < 0.0 || l1_cross_position > 1.0 || l2_cross_position < 0.0 || l2_cross_position > 1.0) {
            return std::nullopt;
        }

        std::vector<Point2D> result = {Point2D{l1.start + l1_vector * l1_cross_position}};
        return result;
    }

    std::optional<std::vector<Point2D>> operator()(const Line &line, const Circle &circle) const {
        if (!line.BoundBox().Overlaps(circle.BoundBox())) {
            return std::nullopt;
        }

        Point2D l_vector = line.AsVector();
        Point2D c_l_vector = line.start - circle.Center();

        // Коэффициенты квадратного уравнения пересечения окружности с прямой
        double a = l_vector.Dot(l_vector);
        double b = 2 * (c_l_vector.Dot(l_vector));
        double c = c_l_vector.Dot(c_l_vector) - circle.radius * circle.radius;
        double discriminant = b * b - 4 * a * c;

        // линия и окружность касается с некой погрешностью, считаем одним пересечением
        if (is_zero(discriminant)) {
            discriminant = 0.0;
        }

        if (discriminant < 0.0) {
            return std::nullopt;
        }

        std::vector<Point2D> intersections{};

        double sqrt_discriminant = std::sqrt(discriminant);
        double t1 = (-b - sqrt_discriminant) / (2 * a);
        double t2 = (-b + sqrt_discriminant) / (2 * a);
        if (t1 >= 0.0 && t1 <= 1.0) {
            intersections.push_back({line.start + l_vector * t1});
        }
        if (discriminant > 0.0 && t2 >= 0.0 && t2 <= 1.0) {
            intersections.push_back({line.start + l_vector * t2});
        }

        return intersections;
    }

    std::optional<std::vector<Point2D>> operator()(const Circle &c, const Line &l) const { return operator()(l, c); }

    std::optional<std::vector<Point2D>> operator()(const Circle &c1, const Circle &c2) const {
        Point2D c_c_vector = c2.Center() - c1.Center();
        double c_c_distance = c_c_vector.Length();

        double sum_radius = c1.radius + c2.radius;
        double dif_radius = std::abs(c1.radius - c2.radius);

        // окружности совпадают с определенной погрешностью
        if (is_zero(c_c_distance) && is_zero(dif_radius)) {
            return std::nullopt;
        }

        // окружности либо далеко друг от друга, либо внутри друг друга, но не пересекаются по радиусам
        if (c_c_distance > sum_radius || c_c_distance < dif_radius) {
            return std::nullopt;
        }

        // окружности касаются
        if (is_zero(c_c_distance - sum_radius)) {
            return std::vector<Point2D>{c1.Center() + c_c_vector * (c1.radius / c_c_distance)};
        }
        if (is_zero(c_c_distance - dif_radius)) {
            return std::vector<Point2D>{c1.Center() - c_c_vector * (c1.radius / c_c_distance)};
        }

        // Окружности пересекаются в двух точках
        double a = (c1.radius * c1.radius - c2.radius * c2.radius + c_c_distance * c_c_distance) / (2 * c_c_distance);
        double h = std::sqrt(c1.radius * c1.radius - a * a);

        Point2D p_cross = c1.Center() + c_c_vector * (a / c_c_distance);
        Point2D perpendicular = Point2D{-c_c_vector.y, c_c_vector.x} * (h / c_c_distance);

        std::vector<Point2D> intersections{};
        intersections.push_back(p_cross + perpendicular);
        intersections.push_back(p_cross - perpendicular);

        return intersections;
    }

    std::optional<std::vector<Point2D>> operator()(const auto &, const auto &) const {
        throw std::logic_error{"It is possible to find intersection for lines and circles only."};
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2).transform([](const auto &points) {
        if (points.size() < 1) {
            throw std::logic_error{"Intersection points vector must contain at least one point."};
        }
        return points[0];
    });
}

}  // namespace geometry::intersections