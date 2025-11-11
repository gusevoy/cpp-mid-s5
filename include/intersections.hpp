#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>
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
    std::vector<Point2D> operator()(const Line &l1, const Line &l2) const {
        double determinant = l1.Direction().Cross(l2.Direction());

        // с определенной точностью считаем линии не пересекающимися, если они коллинеарны
        if (is_zero(determinant)) {
            return {};
        }

        else {  // пересекаются или нет
            // метод Крамера
            const auto det_u = dir_42.Cross(dir_43);
            const auto det_v = dir_12.Cross(dir_42);
            const auto u = det_u / det;
            const auto v = det_v / det;
            bool is_segments_intersect = ((0.0 <= u) && (u <= 1.0)) && ((0.0 <= v) && (v <= 1.0));
            if (is_segments_intersect) {
                const auto p = p1 * u + p2 * (1 - u);
                // const auto p = p3 * v + p4 * (1 - v);
                return p;
            }
        }
        return std::monostate{};
    }

    Point2D operator()(auto &&, auto &&) const {
        throw std::logic_error{"It is possible to find intersection for lines and circles only."};
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) { return std::nullopt; }

}  // namespace geometry::intersections