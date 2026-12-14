#pragma once
#include "Grid.h"

struct Raster {
    Grid::Selection points;
    double inner, outer;
    Raster() : inner(0), outer(0) {}
};

Raster rasterize(const Circle& circle);
