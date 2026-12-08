#ifndef PCSC_FUNCTIONS_H_
#define PCSC_FUNCTIONS_H_
#include "Point.h"
#include <functional>

/**
 * @brief Correspond à une fonction f : R^m -> R^m.
 */
class Functions {
protected:
    std::function<Point(const Point &)> f; ///< Fonction (souvent lambda) qui définit l'expresssion de la fonction
public:
    Functions(std::function<Point(const Point &)> func); ///< Constructeur avec une fonction en argument
    /**
     * @brief Évalue la fonction en un point p dans R^m.
     *
     * @return f(p) sous forme de #Point
     */
    Point evaluate(const Point &p) const;
};


#endif //PCSC_FUNCTIONS_H_
