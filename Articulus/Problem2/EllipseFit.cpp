#include "Fit.h"
#include "LeastSquares.h"

namespace {
    // Closest point in the ellipse's own frame, with a >= b.
    // By symmetry it suffices to solve in the first quadrant.
    Point project(Point p, double a, double b) {
        const double x = std::abs(p.x), y = std::abs(p.y);
        const double gap = a*a - b*b;
        double u, v;
        if (y < 1e-12) {
            // On the major axis the nearest point can be off that axis.
            u = (a*x < gap) ? a*a*x/gap : a;
            v = b*std::sqrt(std::max(0.0, 1 - u*u/(a*a)));
        } else {
            // t is the Lagrange multiplier shifted by b^2. The squared
            // normalized distance to the origin decreases as t increases.
            double low = 0, high = a*x + b*y;
            for (int i = 0; i < 55; ++i) {
                double t = (low + high)/2;
                Point unit(a*x/(t + gap), b*y/t);
                if (unit.squaredLength() > 1) low = t;
                else high = t;
            }
            u = a*a*x/(high + gap);
            v = b*b*y/high;
        }
        return Point(p.x < 0 ? -u : u, p.y < 0 ? -v : v);
    }

    struct EllipseModel : FittedEllipse {
        double residual(Point p, double* gradient) const {
            double c = std::cos(angle), s = std::sin(angle);
            Point d = p - center;
            Point local(c*d.x + s*d.y, -s*d.x + c*d.y);
            Point q = project(local, major, minor);
            Point normal(q.x/(major*major), q.y/(minor*minor));
            double length = normal.length();
            double nx = normal.x/length, ny = normal.y/length;
            // Tangential motion has zero projection onto the unit normal.
            gradient[0] = -c*nx + s*ny;
            gradient[1] = -s*nx - c*ny;
            gradient[2] = -nx*q.x/major;
            gradient[3] = -ny*q.y/minor;
            gradient[4] = nx*q.y - ny*q.x;
            return nx*(local.x - q.x) + ny*(local.y - q.y);
        }
        bool move(const double* step) {
            center.x += step[0];
            center.y += step[1];
            major += step[2];
            minor += step[3];
            angle += step[4];
            if (minor > major) {
                std::swap(major, minor);
                angle += std::acos(-1.0)/2;
            }
            // Prevent unbounded or collapsed shapes on line-like data.
            return minor > 1e-5 && major <= 10*Grid::side;
        }
    };
}

bool fitEllipse(const std::vector<Point>& points, FittedEllipse& result) {
    if (points.size() < 5) return false;
    Point mean = Fit::centroid(points);
    Fit::System<5> equations;
    double xx = 0, xy = 0, yy = 0;
    for (Point p : points) {
        Point q = p - mean;
        double x = q.x, y = q.y;
        xx += x*x;
        xy += x*y;
        yy += y*y;
        // Fix the trace of the quadratic part to 2 to remove scale ambiguity.
        double row[] = {x*x-y*y, 2*x*y, 2*x, 2*y, 1};
        equations.add(row, -q.squaredLength());
    }
    double k[5];
    if (!equations.solve(k)) return false;

    EllipseModel model;
    double delta = std::sqrt(k[0]*k[0] + k[1]*k[1]);
    if (delta < 1 - 1e-10) {
        double det = 1 - delta*delta;
        Point shift((k[1]*k[3] - (1-k[0])*k[2])/det,
                    (k[1]*k[2] - (1+k[0])*k[3])/det);
        double level = -k[4] - k[2]*shift.x - k[3]*shift.y;
        if (level <= 0) return false;
        model.center = Point(mean.x + shift.x, mean.y + shift.y);
        model.angle = 0.5*std::atan2(-k[1], -k[0]);
        model.major = std::sqrt(level/(1-delta));
        model.minor = std::sqrt(level/(1+delta));
    } else {
        // A noisy sample can give an open conic. Start from the principal
        // axes of its covariance instead, then minimize the same distances.
        double spread = Point(xx-yy, 2*xy).length();
        if (xx + yy <= spread) return false;
        model.center = mean;
        model.angle = 0.5*std::atan2(2*xy, xx-yy);
        model.major = std::sqrt((xx + yy + spread)/points.size());
        model.minor = std::sqrt((xx + yy - spread)/points.size());
    }
    if (model.major > 10*Grid::side) return false;
    Fit::refine<5>(points, model);
    result = model;
    return true;
}

