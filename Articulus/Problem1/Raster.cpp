#include "Raster.h"

Raster rasterize(const Circle& circle) {
    Raster result;
    const double radius2 = circle.radius * circle.radius;
    const double epsilon = 1e-12 * std::max(1.0, radius2);
    for (int i = 0; i < Grid::count; ++i) {
        // A sample represents the square of locations nearest to it.
        // The circle visits that square iff its radius lies between the
        // distances to the nearest point and the farthest corner.
        Point offset = Grid::point(i) - circle.center;
        double x = std::abs(offset.x), y = std::abs(offset.y);
        Point nearest(std::max(0.0, x - 0.5), std::max(0.0, y - 0.5));
        Point farthest(x + 0.5, y + 0.5);
        if (nearest.squaredLength() > radius2 + epsilon ||
            farthest.squaredLength() < radius2 - epsilon) continue;

        double d = offset.length();
        if (result.points.none() || d < result.inner) result.inner = d;
        result.outer = std::max(result.outer, d);
        result.points.set(i);
    }
    return result;
}
