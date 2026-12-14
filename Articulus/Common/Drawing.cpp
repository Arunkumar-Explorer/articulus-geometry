#include "Canvas.h"

namespace {
    const double turn = 2.0 * std::acos(-1.0);
    void label(int y, const std::string& text) {
        glRasterPos2i(18, y);
        for (char ch : text) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, ch);
    }
}

void Canvas::drawGrid(const Grid::Selection& selection) {
    Grid::View v = view();
    glEnable(GL_POINT_SMOOTH);
    glPointSize(float(std::max(1.0, v.pitch * 0.4)));
    glBegin(GL_POINTS);
    for (int i = 0; i < Grid::count; ++i) {
        Point p = v.screen(Grid::point(i));
        if (selection[i]) glColor3ub(18, 61, 232);
        else glColor3ub(186, 186, 186);
        glVertex2d(p.x, p.y);
    }
    glEnd();
    glDisable(GL_POINT_SMOOTH);
}

void Canvas::drawCurve(Point center, double a, double b, double angle, bool bound) {
    if (a <= 0 || b <= 0) return;
    Grid::View v = view();
    Point c = v.screen(center);
    a *= v.pitch;
    b *= v.pitch;
    int segments = int(std::max(64.0, std::min(16384.0, 8*std::sqrt(std::max(a,b)))));
    glPushMatrix();
    glTranslated(c.x, c.y, 0);
    glRotated(360.0 * angle / turn, 0, 0, 1);
    // Draw a solid stroke and feather the two edges over one pixel.
    // This also works when the driver limits the supported line width.
    const double half = bound ? 0.75 : 2.0;
    const double offsets[] = {-half-0.5, -half+0.5, half-0.5, half+0.5};
    const GLubyte alpha[] = {0, 255, 255, 0};
    Point previous[4];
    glBegin(GL_QUADS);
    for (int i = 0; i <= segments; ++i) {
        double theta = turn*i/segments;
        double x = std::cos(theta), y = std::sin(theta);
        Point normal(b*x, a*y);
        double length = normal.length();
        Point current[4];
        for (int j = 0; j < 4; ++j) {
            double scale = offsets[j]/length;
            current[j] = Point(a*x + scale*normal.x, b*y + scale*normal.y);
        }
        if (i > 0) {
            for (int j = 0; j < 3; ++j) {
                for (int k = j; k <= j+1; ++k) {
                    if (bound) glColor4ub(224, 30, 43, alpha[k]);
                    else glColor4ub(12, 44, 198, alpha[k]);
                    const Point& first = k == j ? previous[k] : current[k];
                    const Point& last = k == j ? current[k] : previous[k];
                    glVertex2d(first.x, first.y);
                    glVertex2d(last.x, last.y);
                }
            }
        }
        std::copy(current, current+4, previous);
    }
    glEnd();
    glPopMatrix();
}

void Canvas::drawFooter(const std::string& status, const char* controls) {
    int top = int(_height) - footer;
    glColor3ub(241, 245, 251);
    glRecti(0, top, _width, _height);
    glColor3ub(206, 216, 232);
    glRecti(0, top, _width, top+1);
    glColor3ub(24, 50, 93);
    label(top + 22, status);
    glColor3ub(68, 85, 108);
    label(top + 42, controls);
}
