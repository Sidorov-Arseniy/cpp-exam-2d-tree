#pragma once

#include <cstddef>
#include <iosfwd>
#include <iterator>
#include <optional>
#include <string>
#include <utility>

class Point {
public:
    Point(double x, double y);
    double x() const;
    double y() const;
    double distance(const Point&) const;
    bool operator<(const Point&) const;
    bool operator>(const Point&) const;
    bool operator<=(const Point&) const;
    bool operator>=(const Point&) const;
    bool operator==(const Point&) const;
    bool operator!=(const Point&) const;
    friend std::ostream& operator<<(std::ostream&, const Point&);
};

class Rect {
public:
    Rect(const Point& left_bottom, const Point& right_top);
    double xmin() const;
    double ymin() const;
    double xmax() const;
    double ymax() const;
    double distance(const Point&) const;
    bool contains(const Point&) const;
    bool intersects(const Rect&) const;
};

namespace rbtree {
class PointSet {
public:
    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Point;
        using difference_type = std::ptrdiff_t;
        using pointer = const Point*;
        using reference = const Point&;

        reference operator*() const;
        pointer operator->() const;
        iterator& operator++();
        iterator operator++(int);
        friend bool operator==(const iterator&, const iterator&);
        friend bool operator!=(const iterator&, const iterator&);
    };

    PointSet(const std::string& filename = {});
    bool empty() const;
    std::size_t size() const;
    void put(const Point&);
    bool contains(const Point&) const;
    iterator begin() const;
    iterator end() const;
    std::pair<iterator, iterator> range(const Rect&) const;
    std::optional<Point> nearest(const Point&) const;
    std::pair<iterator, iterator> nearest(const Point&, std::size_t k) const;
    friend std::ostream& operator<<(std::ostream&, const PointSet&);
};
} // namespace rbtree

namespace kdtree {
class PointSet {
public:
    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Point;
        using difference_type = std::ptrdiff_t;
        using pointer = const Point*;
        using reference = const Point&;

        reference operator*() const;
        pointer operator->() const;
        iterator& operator++();
        iterator operator++(int);
        friend bool operator==(const iterator&, const iterator&);
        friend bool operator!=(const iterator&, const iterator&);
    };

    PointSet(const std::string& filename = {});
    bool empty() const;
    std::size_t size() const;
    void put(const Point&);
    bool contains(const Point&) const;
    iterator begin() const;
    iterator end() const;
    std::pair<iterator, iterator> range(const Rect&) const;
    std::optional<Point> nearest(const Point&) const;
    std::pair<iterator, iterator> nearest(const Point&, std::size_t k) const;
    friend std::ostream& operator<<(std::ostream&, const PointSet&);
};
} // namespace kdtree
