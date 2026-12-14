#include "Fit.h"
#include "LeastSquares.h"

namespace {
    struct CircleModel : Circle {
        double residual(Point p, double* gradient) const {
            Point delta = center - p;
            double distance = delta.length();
            gradient[0] = distance > 0 ? delta.x/distance : 0;
            gradient[1] = distance > 0 ? delta.y/distance : 0;
            gradient[2] = -1;
            return distance - radius;
        }
        bool move(const double* step) {
            center.x += step[0];
            center.y += step[1];
            radius += step[2];
            return radius > 0;
        }
    };
}

bool fitCircle(const std::vector<Point>& points, Circle& result) {
    if (points.size() < 3) return false;
    Point mean = Fit::centroid(points);
    Fit::System<2> system;
    // In mean-centered coordinates the constant term drops out of
    // both center equations because sum(x) = sum(y) = 0.
    for (Point p : points) {
        Point q = p - mean;
        double row[] = {2*q.x, 2*q.y};
        system.add(row, q.squaredLength());
    }
    double offset[2];
    if (!system.solve(offset)) return false; // collinear or coincident
    CircleModel model;
    model.center = Point(mean.x + offset[0], mean.y + offset[1]);
    for (Point p : points) model.radius += (p - model.center).length();
    model.radius /= points.size();
    Fit::refine<3>(points, model);
    result = model;
    return true;
}
