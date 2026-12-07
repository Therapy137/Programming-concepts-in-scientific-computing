#ifndef PCSC_FUNCTIONS_H_
#define PCSC_FUNCTIONS_H_
#include "Point.h"
#include <functional>


class Functions {
protected:
    std::function<Point(const Point&)> f;
public:
    Functions() = default;
    virtual ~Functions() = default;
    Functions(std::function<Point(const Point &)> func);
    Point evaluate(const Point &p) const; };


#endif //PCSC_FUNCTIONS_H_
