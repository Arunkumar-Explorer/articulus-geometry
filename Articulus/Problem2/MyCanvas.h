#pragma once
#include "Canvas.h"
#include "Fit.h"

class MyCanvas : public Canvas {
    enum Shape { None, Round, Oval };
    Shape shape;
    Grid::Selection selected;
    Circle circle;
    FittedEllipse ellipse;
    std::string message;
public:
    MyCanvas() : shape(None) {}
    const char* title() const { return "Problem 2  |  Best-fit circle and ellipse"; }
    void display() override;
    void onMouseButton(int button, int action, int x, int y) override;
    void onKeyboard(unsigned char key, int, int) override;
};


