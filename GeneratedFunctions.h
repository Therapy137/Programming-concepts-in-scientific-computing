#ifndef GENERATED_FUNCTIONS_H
#define GENERATED_FUNCTIONS_H

#include "Functions.h"
#include <cmath>

inline Functions f([](const Point& p) {
    double x = p[0];
    double y = p[1];
    return Point{
        exp(-x*x),
        0,
        y
    };
});

#endif
