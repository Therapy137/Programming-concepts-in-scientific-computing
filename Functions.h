
#ifndef MYPROJECT_FUNCTIONS_H
#define MYPROJECT_FUNCTIONS_H
#include "Point.h"
#include <functional>
#include <iostream>

class Functions {
protected:
    std::function<Point(const Point&)> f;
public:
    Functions() = default;
    virtual ~Functions() = default;
    Functions(std::function<Point(const Point &)> func);
    Point evaluate(const Point &p) const; };


#endif //MYPROJECT_FUNCTIONS_H
