#pragma once
#include <algorithm>
#include <cmath>
#include <bitset>
#include <vector>

struct Point {
    double x, y;
    Point(double xValue = 0, double yValue = 0) : x(xValue), y(yValue) {}
    Point operator-(Point p) const { return Point(x - p.x, y - p.y); }
    double squaredLength() const { return x*x + y*y; }
    double length() const { return std::sqrt(squaredLength()); }
};

struct Circle {
    Point center;
    double radius;
    Circle(Point c = Point(), double r = 0) : center(c), radius(r) {}
};

namespace Grid {
    const int side = 20;
    const int count = side * side;
    typedef std::bitset<count> Selection;

    inline Point point(int index) { return Point(index % side, index / side); }

    // The same scale along both axes preserves circular geometry after resize.
    class View {
        Point origin;
    public:
        double pitch;
        View(int width, int height) {
            pitch = std::max(1, std::min(width, height)) / double(side + 1);
            double span = (side - 1) * pitch;
            origin = Point((width - span) / 2, (height - span) / 2);
        }
        Point screen(Point p) const {
            return Point(origin.x + pitch*p.x, origin.y + pitch*p.y);
        }
        Point logical(Point p) const {
            return Point((p.x - origin.x)/pitch, (p.y - origin.y)/pitch);
        }
        int hit(Point pixel) const {
            Point p = logical(pixel);
            int x = int(std::floor(p.x + 0.5)), y = int(std::floor(p.y + 0.5));
            if (x < 0 || y < 0 || x >= side || y >= side) return -1;
            const double tolerance = 0.34;
            return (p - Point(x, y)).squaredLength() <= tolerance*tolerance
                ? y*side + x : -1;
        }
    };
}
