#include "primitives.h"

#include <cmath>
#include <future>
#include <vector>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string_view>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void geometry() {
    const Point origin(0, 0);
    const Point edge(2, 0);
    const Rect box(origin, Point(2, 1));
    require(origin < edge, "Points must be ordered lexicographically");
    require(std::abs(origin.distance(Point(3, 4)) - 5) < 1e-12, "Wrong point distance");
    require(box.contains(edge), "A rectangle includes its boundary");
    require(!box.contains(Point(3, 1)), "Outside point was included");
    require(box.intersects(Rect(edge, Point(3, 1))), "Touching rectangles intersect");
    require(!box.intersects(Rect(Point(3, 0), Point(4, 1))), "Disjoint rectangles intersected");
    require(std::abs(box.distance(Point(5, 5)) - 5) < 1e-12, "Wrong rectangle distance");
    require(box.distance(edge) == 0, "Distance to the boundary must be zero");
}

template<class PointSet>
void point_set() {
    const Point origin(0, 0);
    const Point edge(2, 0);
    const Point top(2, 2);
    const Point query(2, 1.5);
    PointSet points;
    require(points.empty() && points.size() == 0, "New set must be empty");
    require(points.begin() == points.end(), "Empty set iterators differ");
    require(!points.nearest(query), "Empty set has no nearest point");

    points.put(origin);
    points.put(edge);
    points.put(top);
    points.put(edge);
    require(points.size() == 3 && points.contains(edge), "Insertion or duplicate handling failed");
    require(!points.contains(query), "contains returned true for a missing point");
    require(std::set<Point>(points.begin(), points.end()) == std::set<Point>{origin, edge, top},
            "Iteration did not visit the stored points");

    const auto selected = points.range(Rect(origin, Point(2, 1)));
    const auto close = points.nearest(query, 2);
    require(std::set<Point>(selected.first, selected.second) == std::set<Point>{origin, edge},
            "Range query failed or its result was invalidated by a later query");
    require(std::set<Point>(close.first, close.second) == std::set<Point>{edge, top},
            "Wrong two nearest points");
    require(points.nearest(query) == std::optional<Point>{top}, "Wrong nearest point");
    const auto none = points.nearest(query, 0);
    require(none.first == none.second, "k=0 must return an empty range");
    const auto all = points.nearest(query, 100);
    require(std::distance(all.first, all.second) == 3, "k>size must return all points");
    auto first = points.begin();
    auto second = points.begin();
    require(first == second, "Repeated begin calls must refer to the same position");
    const auto previous = first++;
    require(previous == second && previous != first, "Postincrement or iterator copying failed");
    ++second;
    require(first == second, "Independent iterators diverged");

    PointSet from_file("points.txt");
    require(from_file.size() == 3 && from_file.contains(top), "File loading or deduplication failed");
    const auto& shared = from_file;
    std::vector<std::future<void>> readers;
    for (int i = 0; i < 8; ++i) {
        readers.push_back(std::async(std::launch::async, [&shared, origin, top, query, i] {
            const auto nearby = shared.nearest(query, i % 4);
            const auto rectangle = shared.range(Rect(origin, top));
            require(std::distance(nearby.first, nearby.second) == i % 4,
                    "Concurrent nearest query returned the wrong number of points");
            require(std::distance(rectangle.first, rectangle.second) == 3,
                    "Concurrent range query returned the wrong number of points");
        }));
    }
    for (auto& reader : readers) {
        reader.get();
    }

    auto copy = points;
    copy.put(Point(-1, -1));
    require(points.size() == 3 && copy.size() == 4, "Copies must be independent");
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        return 2;
    }
    try {
        const std::string_view test = argv[1];
        if (test == "geometry") {
            geometry();
        } else if (test == "rbtree") {
            point_set<rbtree::PointSet>();
        } else if (test == "kdtree") {
            point_set<kdtree::PointSet>();
        } else {
            return 2;
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
