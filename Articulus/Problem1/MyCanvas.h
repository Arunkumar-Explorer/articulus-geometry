#pragma once
#include "Canvas.h"
#include "Raster.h"

class MyCanvas : public Canvas {
    enum State { Empty, Dragging, Complete };
    State state;
    Circle circle;
    Raster raster;
public:
    MyCanvas() : state(Empty) {}
    const char* title() const { return "Problem 1  |  Circle rasterization"; }
    void display() override;
    void onMouseButton(int button, int action, int x, int y) override;
    void onMotion(int x, int y) override;
    void onKeyboard(unsigned char key, int, int) override;
};
