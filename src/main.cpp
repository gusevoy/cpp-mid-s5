#include "geometry.hpp"

#include "convex_hull.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <numeric>
#include <print>
#include <ranges>
#include <variant>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const Shape &shape, std::span<const Shape> others) {
    std::println("\n=== Intersections ===");

    /*
     * Используйте ranges чтобы оставить только фигуры,
     * поддерживающие возможность находить пересечения между собой
     *
     * Затем примените монадический интерфейс для обработки результатов:
     *     - Пересечение найдено в точке A между фигурами B и C
     *     - Фигуры B и C не пересекаются
     */

    rng::for_each(others, [&shape](const Shape &other) {
        try {
            auto intersections = std::visit(intersections::IntersectionVisitor{}, shape, other);
            if (intersections.has_value()) {
                std::println("Пересечение найдено в точках {} между фигурами {} и {}.", intersections.value(), shape,
                             other);
            } else {
                std::println("Фигуры {} и {} не пересекаются.", shape, other);
            }
        } catch (const std::logic_error &) {
        }
    });
}

void PrintDistancesFromPointToShapes(Point2D p, std::span<const Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    /*
     * Используйте ranges чтобы выбрать любые 5 фигур из списка.
     * Затем найдите расстояния от заданной точки до всех выбранных фигур.
     * Выведите результат в формате "Расстояние от точки P до фигуры S равно D"
     */
    rng::for_each(shapes | views::take(5), [&p](const Shape &shape) {
        std::println("Расстояние от точки {} до фигуры {} равно {:.2f}", p, shape, queries::DistanceToPoint(shape, p));
    });
}

void PerformShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Найти все пересечения между фигурами используя метод Bounding Box
     *     - Найти самую высокую фигуру (чья высота наибольшая)expected
     *     - Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
     */

    std::println("Все пересечения между фигурами используя метод Bounding Box:");
    auto intersected_shapes = views::cartesian_product(shapes, shapes) | views::filter([](const auto &pair) {
                                  auto &[s1, s2] = pair;
                                  return &s1 < &s2 && queries::BoundingBoxesOverlap(s1, s2);
                              });
    rng::for_each(intersected_shapes, [](const auto &pair) {
        auto &[s1, s2] = pair;
        std::println("\t{} - {}", s1, s2);
    });

    std::println("Самая высокая фигура:");
    if (auto it = rng::max_element(shapes, {}, &queries::GetHeight); it != shapes.end()) {
        std::println("\t{}", *it);
    }

    std::println("Расстояние для одной пары фигур, из тех, для которых возможен такой расчет:");
    auto distances = views::cartesian_product(shapes, shapes) | views::filter([](const auto &pair) {
                         auto &[s1, s2] = pair;
                         return &s1 < &s2;
                     }) |
                     views::transform([](const auto &pair) {
                         auto &[s1, s2] = pair;
                         return std::tuple{s1, s2, queries::DistanceBetweenShapes(s1, s2)};
                     }) |
                     views::filter([](const auto &tuple) {
                         auto &dist = std::get<2>(tuple);
                         return dist.has_value();
                     }) |
                     views::take(1);

    if (!distances.empty()) {
        rng::for_each(distances, [](const auto &tuple) {
            auto &[s1, s2, dist] = tuple;
            std::println("\t{} - {} Distance: {:.2f}", s1, s2, *dist);
        });
    }
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Вывести 3 любые фигуры, которые находятся выше 50.0
     *     - Вывести фигуры с наименьшей и с наибольшей высотами
     */
    auto high_shapes =
        shapes | views::filter([](const Shape &shape) { return queries::GetHeight(shape) > 50.0; }) | views::take(3);

    std::println("3 фигуры, которые находятся выше 50.0 (если есть):");
    std::ranges::for_each(
        high_shapes, [](const Shape &shape) { std::println("\t{} Height: {:.2f}", shape, queries::GetHeight(shape)); });

    std::println("Фигуры с наименьшей и с наибольшей высотами:");
    if (!shapes.empty()) {
        auto min_shape =
            std::ranges::min_element(shapes, {}, [](const Shape &shape) { return queries::GetHeight(shape); });
        auto max_shape =
            std::ranges::max_element(shapes, {}, [](const Shape &shape) { return queries::GetHeight(shape); });

        std::println("\tMin: {} Height: {:.2f}", *min_shape, queries::GetHeight(*min_shape));
        std::println("\tMax: {} Height: {:.2f}", *max_shape, queries::GetHeight(*max_shape));
    }
}

int main() {
    std::vector<Shape> shapes = utils::ParseShapes("circle 0 0 2.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 "
                                                   "0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1");
    std::println("Parsed {} shapes", shapes.size());

    // Выведите индекс каждой фигуры и её высоту
    rng::for_each(views::enumerate(shapes), [](const auto &pair) {
        auto [i, shape] = pair;
        std::println("{}. {} Height: {}", i, shape, queries::GetHeight(shape));
    });

    //
    // Вызываем разработанные функции
    //
    PrintAllIntersections(shapes[0], shapes);

    PrintDistancesFromPointToShapes(Point2D{10.0, 10.0}, shapes);

    PerformShapeAnalysis(shapes);

    PerformExtraShapeAnalysis(shapes);

    //
    // Рисуем все фигуры
    //
    // Важно: после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 2ой график
    //
    geometry::visualization::Draw(shapes);

    //
    // Формируем список из вершин всех фигур
    //
    std::vector<Point2D> points;

    /* ваш код здесь */
    points =
        shapes | views::transform([](const Shape &shape) {
            return std::visit(
                [](const auto &shape) { return shape.Vertices() | std::ranges::to<std::vector<Point2D>>(); }, shape);
        }) |
        views::join | rng::to<std::vector<Point2D>>();

    //
    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    //

    /* ваш код здесь */
    auto convex_hull_result = convex_hull::GrahamScan(points);
    Polygon convex_hull_poly(convex_hull_result);
    shapes.push_back(convex_hull_poly);
    geometry::visualization::Draw(shapes);

    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        //
        // Используйте список точек points или свой, чтобы
        // выполнить алгоритм триангуляции Делоне алгоритмом Боуэра-Ватсона
        //
        // После успешного завершения алгоритма - выведите результат для проверки
        // используя geometry::visualization::Draw
        //
        auto triangulation_result = geometry::triangulation::DelaunayTriangulation(points);
        geometry::visualization::Draw(triangulation_result);
    }
    return 0;
}