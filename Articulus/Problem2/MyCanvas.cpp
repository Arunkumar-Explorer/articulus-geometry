#include "MyCanvas.h"
#include <cstdlib>
#include <iomanip>
#include <sstream>

void MyCanvas::onMouseButton(int button, int action, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || action != GLUT_DOWN) return;
    int index = view().hit(Point(x, y));
    if (index < 0) return;
    selected.flip(index);
    shape = None;
    message.clear();
    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == 'c' || key == 'C') {
        selected.reset();
        shape = None;
        message.clear();
    } else if (key == 'G' || key == 'g' || key == 'E' || key == 'e') {
        std::vector<Point> points;
        for (int i = 0; i < Grid::count; ++i)
            if (selected[i]) points.push_back(Grid::point(i));
        shape = None;
        message.clear();
        if (key == 'G' || key == 'g') {
            if (fitCircle(points, circle)) shape = Round;
            else message = "Select at least 3 points that do not lie on one line.";
        } else {
            if (fitEllipse(points, ellipse)) shape = Oval;
            else message = "Select at least 5 points spread around an ellipse.";
        }
    }
    refresh();
}

void MyCanvas::display() {
    clear();
    drawGrid(selected);
    std::ostringstream status;
    status << std::fixed << std::setprecision(2) << selected.count() << " selected    /    ";
    if (shape == Round) {
        drawCircle(circle);
        status << "Circle radius " << circle.radius;
    } else if (shape == Oval) {
        drawCurve(ellipse.center, ellipse.major, ellipse.minor, ellipse.angle);
        status << "Ellipse semi-axes " << ellipse.major << " and " << ellipse.minor;
    } else status << (message.empty() ? "Click points to select or deselect" : message);
    drawFooter(status.str(), "G  Fit circle    /    E  Fit ellipse    /    C  Clear    /    Esc  Exit");
    swapBuffers();
}
