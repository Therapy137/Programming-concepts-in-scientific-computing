#ifndef PCSC_FUNCTIONS_H_
#define PCSC_FUNCTIONS_H_
#include "Point.h"
#include <functional>

/**
 * @brief Corresponds to a function f : R^m -> R^m.
 */
class Functions {
protected:
    std::function<Point(const Point &)> f; ///< Function (often a lambda) that defines the expression of the function
public:
    Functions(std::function<Point(const Point &)> func); ///< Constructor taking a function as an argument
    /**
     * @brief Evaluates the function at a point p in R^m.
     *
     * @return f(p) as a #Point
     */
    Point evaluate(const Point &p) const;
};


#endif //PCSC_FUNCTIONS_H_