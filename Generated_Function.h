#ifndef PCSC_GENERATED_FUNCTIONS_H_
#define PCSC_GENERATED_FUNCTIONS_H_

#include "lib/Functions.h"
#include "lib/Point.h"
#include <cmath>

inline Functions f([](const Point& p) {
    double x = p[0];
    double y = p[1];
    double z = p[2];
    return Point{ exp(-x*y*cos(x*y*z))*sin(x)};});

#endif //PCSC_GENERATED_FUNCTIONS_H_
