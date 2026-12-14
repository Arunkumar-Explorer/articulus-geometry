#include "MyCanvas.h"
#include <iomanip>
#include <sstream>
#include <cstdlib>

void MyCanvas::onMouseButton(int button, int action, int x, int y) {
    if (button != GLUT_LEFT_BUTTON) return;
    if (action == GLUT_DOWN) {
        if (y >= int(_height) - footer) return;
        raster = Raster();
        circle = Circle(view().logical(Point(x, y)));
        state = Dragging;
    } else if (state == Dragging) {
        // The release can be at a different pixel than the last motion event.
        circle.radius = (view().logical(Point(x, y)) - circle.center).length();
        state = circle.radius > 0 ? Complete : Empty;
        if (state == Complete) raster = rasterize(circle);
    }
    refresh();
}

void MyCanvas::onMotion(int x, int y) {
    if (state != Dragging) return;
    circle.radius = (view().logical(Point(x, y)) - circle.center).length();
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == 'c' || key == 'C') {
        state = Empty;
        raster = Raster();
        refresh();
    }
}

void MyCanvas::display() {
    clear();
    drawGrid(raster.points);
    std::ostringstream status;
    status << std::fixed << std::setprecision(2);
    if (state == Empty) status << "Circle rasterization    /    20 x 20 grid";
    else {
        drawCircle(circle);
        status << "Radius " << circle.radius;
        if (state == Complete && raster.points.any()) {
            drawCircle(Circle(circle.center, raster.inner), true);
            drawCircle(Circle(circle.center, raster.outer), true);
            status << "    /    Inner " << raster.inner << "    /    Outer " << raster.outer
                   << "    /    " << raster.points.count() << " points";
        } else if (state == Complete) status << "    /    Outside the grid";
        else status << "    /    Release to highlight points";
    }
    drawFooter(status.str(), "Drag from center to edge    /    C  Clear    /    Esc  Exit");
    swapBuffers();
}
