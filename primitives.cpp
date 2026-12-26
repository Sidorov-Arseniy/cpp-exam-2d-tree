#include "primitives.h"

#include <stdexcept>

namespace {
[[noreturn]] void unimplemented(const char* method) {
    throw std::logic_error(method);
}
} // namespace

Point::Point(double, double) { unimplemented("Point::Point"); }
double Point::x() const { unimplemented("Point::x"); }
double Point::y() const { unimplemented("Point::y"); }
double Point::distance(const Point&) const { unimplemented("Point::distance"); }
bool Point::operator<(const Point&) const { unimplemented("Point::operator<"); }
bool Point::operator>(const Point&) const { unimplemented("Point::operator>"); }
bool Point::operator<=(const Point&) const { unimplemented("Point::operator<="); }
bool Point::operator>=(const Point&) const { unimplemented("Point::operator>="); }
bool Point::operator==(const Point&) const { unimplemented("Point::operator=="); }
bool Point::operator!=(const Point&) const { unimplemented("Point::operator!="); }
std::ostream& operator<<(std::ostream&, const Point&) { unimplemented("Point output"); }

Rect::Rect(const Point&, const Point&) { unimplemented("Rect::Rect"); }
double Rect::xmin() const { unimplemented("Rect::xmin"); }
double Rect::ymin() const { unimplemented("Rect::ymin"); }
double Rect::xmax() const { unimplemented("Rect::xmax"); }
double Rect::ymax() const { unimplemented("Rect::ymax"); }
double Rect::distance(const Point&) const { unimplemented("Rect::distance"); }
bool Rect::contains(const Point&) const { unimplemented("Rect::contains"); }
bool Rect::intersects(const Rect&) const { unimplemented("Rect::intersects"); }

namespace rbtree {
PointSet::PointSet(const std::string&) { unimplemented("rbtree::PointSet constructor"); }
bool PointSet::empty() const { unimplemented("PointSet::empty"); }
std::size_t PointSet::size() const { unimplemented("PointSet::size"); }
void PointSet::put(const Point&) { unimplemented("PointSet::put"); }
bool PointSet::contains(const Point&) const { unimplemented("PointSet::contains"); }
PointSet::iterator PointSet::begin() const { unimplemented("PointSet::begin"); }
PointSet::iterator PointSet::end() const { unimplemented("PointSet::end"); }
std::pair<PointSet::iterator, PointSet::iterator> PointSet::range(const Rect&) const {
    unimplemented("PointSet::range");
}
std::optional<Point> PointSet::nearest(const Point&) const {
    unimplemented("PointSet::nearest");
}
std::pair<PointSet::iterator, PointSet::iterator> PointSet::nearest(const Point&, std::size_t) const {
    unimplemented("PointSet::nearest k");
}
std::ostream& operator<<(std::ostream&, const PointSet&) { unimplemented("PointSet output"); }

PointSet::iterator::reference PointSet::iterator::operator*() const {
    unimplemented("iterator::operator*");
}
PointSet::iterator::pointer PointSet::iterator::operator->() const {
    unimplemented("iterator::operator->");
}
PointSet::iterator& PointSet::iterator::operator++() { unimplemented("iterator::operator++"); }
PointSet::iterator PointSet::iterator::operator++(int) { unimplemented("iterator::operator++(int)"); }
bool operator==(const PointSet::iterator&, const PointSet::iterator&) {
    unimplemented("iterator equality");
}
bool operator!=(const PointSet::iterator&, const PointSet::iterator&) {
    unimplemented("iterator inequality");
}
} // namespace rbtree

namespace kdtree {
PointSet::PointSet(const std::string&) { unimplemented("kdtree::PointSet constructor"); }
bool PointSet::empty() const { unimplemented("PointSet::empty"); }
std::size_t PointSet::size() const { unimplemented("PointSet::size"); }
void PointSet::put(const Point&) { unimplemented("PointSet::put"); }
bool PointSet::contains(const Point&) const { unimplemented("PointSet::contains"); }
PointSet::iterator PointSet::begin() const { unimplemented("PointSet::begin"); }
PointSet::iterator PointSet::end() const { unimplemented("PointSet::end"); }
std::pair<PointSet::iterator, PointSet::iterator> PointSet::range(const Rect&) const {
    unimplemented("PointSet::range");
}
std::optional<Point> PointSet::nearest(const Point&) const {
    unimplemented("PointSet::nearest");
}
std::pair<PointSet::iterator, PointSet::iterator> PointSet::nearest(const Point&, std::size_t) const {
    unimplemented("PointSet::nearest k");
}
std::ostream& operator<<(std::ostream&, const PointSet&) { unimplemented("PointSet output"); }

PointSet::iterator::reference PointSet::iterator::operator*() const {
    unimplemented("iterator::operator*");
}
PointSet::iterator::pointer PointSet::iterator::operator->() const {
    unimplemented("iterator::operator->");
}
PointSet::iterator& PointSet::iterator::operator++() { unimplemented("iterator::operator++"); }
PointSet::iterator PointSet::iterator::operator++(int) { unimplemented("iterator::operator++(int)"); }
bool operator==(const PointSet::iterator&, const PointSet::iterator&) {
    unimplemented("iterator equality");
}
bool operator!=(const PointSet::iterator&, const PointSet::iterator&) {
    unimplemented("iterator inequality");
}
} // namespace kdtree
