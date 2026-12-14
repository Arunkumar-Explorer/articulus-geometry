#pragma once
#include "Grid.h"

struct FittedEllipse {
    Point center;
    double major, minor, angle;
    FittedEllipse() : major(0), minor(0), angle(0) {}
};

bool fitCircle(const std::vector<Point>& points, Circle& result);
bool fitEllipse(const std::vector<Point>& points, FittedEllipse& result);

