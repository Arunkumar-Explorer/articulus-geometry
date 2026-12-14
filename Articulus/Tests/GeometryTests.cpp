#include "Raster.h"
#include "Fit.h"
#include <iostream>
#include <stdexcept>

namespace {
    void check(bool condition, const char* test) {
        if (!condition) throw std::runtime_error(test);
        std::cout << "PASS  " << test << '\n';
    }
    bool close(double actual, double expected) {
        return std::abs(actual - expected) < 1e-7;
    }
}

int main() {
    try {
        Grid::View view(810, 420);
        Point p(4.125, 6.7);
        check((view.logical(view.screen(p))-p).length() < 1e-12, "fractional center after resize");
        check(view.hit(view.screen(Point(19,19))) == 399 && view.hit(view.screen(Point(0,0))) == 0,
              "corner hits");
        check(view.hit(view.screen(Point(5.5,9))) == -1 && view.hit(Point(-1,-1)) == -1,
              "blank space and margins");
        Raster small = rasterize(Circle(Point(4.2, 5.1), 0.1));
        check(small.points.count()==1 && small.points[104], "tiny off-grid circle");
        Raster unit = rasterize(Circle(Point(10,10),1));
        check(unit.points.count()==8 && close(unit.inner,1) && close(unit.outer,std::sqrt(2.0)),
              "eight neighbors and exact bounds");
        check(rasterize(Circle(Point(5,5),0.5)).points.count()==5, "edge ties");
        check(rasterize(Circle(Point(0,0),1)).points.count()==3, "corner clipping");
        check(rasterize(Circle(Point(0,0),40)).points.none(), "outside grid");

        Circle path(Point(8.23,9.41), 7.19);
        Raster raster = rasterize(path);
        Grid::Selection sampled;
        for (int i=0; i<100000; ++i) {
            double t = (2*std::acos(-1.0))*i/100000;
            int x = int(path.center.x + path.radius*std::cos(t) + 0.5);
            int y = int(path.center.y + path.radius*std::sin(t) + 0.5);
            sampled.set(y*Grid::side+x);
        }
        check(sampled == raster.points, "agreement with 100000 independent angular samples");
        Circle circle;
        FittedEllipse ellipse;
        std::vector<Point> points;
        for (int i=0; i<6; ++i) {
            if (fitCircle(points,circle) || fitEllipse(points,ellipse))
                throw std::runtime_error("underdetermined input");
            points.push_back(Point(i,2*i+1));
        }
        check(!fitCircle(points,circle) && !fitEllipse(points,ellipse), "insufficient or collinear points");
        points = { Point(0,0), Point(6,0), Point(0,8) };
        check(fitCircle(points,circle) && close(circle.radius,5) &&
              (circle.center-Point(3,4)).length()<1e-8, "three-point circumcircle");
        points = { Point(4,10),Point(16,10),Point(10,5),Point(10,15) };
        check(fitCircle(points,circle) && close(circle.radius,5.5) &&
              (circle.center-Point(10,10)).length()<1e-8, "noisy circle with known radial mean");
        points.clear();
        for (int i=0; i<Grid::count; ++i) points.push_back(Grid::point(i));
        check(fitCircle(points,circle) && (circle.center-Point(9.5,9.5)).length()<1e-7,
              "all 400 points");
        points.clear();
        for (int i=0; i<17; ++i) {
            double x = 7*std::cos(0.35*i), y = 3*std::sin(0.35*i);
            points.push_back(Point(10+0.8*x-0.6*y,9+0.6*x+0.8*y));
        }
        check(fitEllipse(points,ellipse) && close(ellipse.major,7) && close(ellipse.minor,3)
              && close(std::abs(std::sin(ellipse.angle)),0.6)
              && (ellipse.center-Point(10,9)).length()<1e-7, "rotated exact ellipse");
        for (Point& q : points) { q.x = std::floor(q.x+0.5); q.y = std::floor(q.y+0.5); }
        check(fitEllipse(points,ellipse) && std::abs(ellipse.major-7)<0.6 &&
              std::abs(ellipse.minor-3)<0.6 && (ellipse.center-Point(10,9)).length()<0.6,
              "noisy rotated ellipse");
    } catch (const std::exception& error) {
        std::cerr << "FAIL  " << error.what() << '\n';
        return 1;
    }
    return 0;
}
