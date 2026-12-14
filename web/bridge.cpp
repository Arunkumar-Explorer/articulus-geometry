#include "Raster.h"
#include "Fit.h"
#include <emscripten.h>

// The web view exchanges integer grid indices and measurements in grid units.
namespace {
    Grid::Selection selected;
    double values[5];
}

extern "C" {
    EMSCRIPTEN_KEEPALIVE void resetGrid() { selected.reset(); }
    EMSCRIPTEN_KEEPALIVE int marked(int i) {
        return i >= 0 && i < Grid::count && selected[i];
    }
    EMSCRIPTEN_KEEPALIVE void togglePoint(int i) {
        if (i >= 0 && i < Grid::count) selected.flip(i);
    }
    EMSCRIPTEN_KEEPALIVE double valueAt(int i) {
        return i >= 0 && i < 5 ? values[i] : 0;
    }
    EMSCRIPTEN_KEEPALIVE void drawRaster(double x, double y, double radius) {
        Raster r = rasterize(Circle(Point(x,y),radius));
        selected = r.points;
        values[0] = r.inner;
        values[1] = r.outer;
    }
    EMSCRIPTEN_KEEPALIVE int calculateFit(int oval) {
        std::vector<Point> points;
        for (int i = 0; i < Grid::count; ++i)
            if (selected[i]) points.push_back(Grid::point(i));
        FittedEllipse shape;
        if (oval) {
            if (!fitEllipse(points, shape)) return 0;
        } else {
            Circle c;
            if (!fitCircle(points, c)) return 0;
            shape.center = c.center;
            shape.major = shape.minor = c.radius;
        }
        values[0] = shape.center.x;
        values[1] = shape.center.y;
        values[2] = shape.major;
        values[3] = shape.minor;
        values[4] = shape.angle;
        return 1;
    }
}
