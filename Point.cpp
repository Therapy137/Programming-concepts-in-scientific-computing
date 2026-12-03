
#include "Point.h"
#include <stdexcept>
#include <iostream>
#include <iomanip>

Point::Point(std::initializer_list<double> values) : p(values) {};
double Point::operator[](std::size_t i) const {
    return p.at(i);};


Point Point::operator+(const Point &other) const {
    if (p.size() != other.p.size())
        throw std::invalid_argument("Dimensions incompatibles");
    Point result = *this;
    for (std::size_t i = 0; i < p.size(); i++)
        result.p[i] += other.p[i];
    return result;}

Point Point::operator-(const Point &other) const {
    if (p.size() != other.p.size())
        throw std::invalid_argument("Dimensions incompatibles");
    Point result = *this;
    for (size_t i = 0; i < p.size(); i++)
        result.p[i] -= other.p[i];
    return result;}

Point Point::operator*(double scalar) const {
    Point result = *this;
    for (size_t i = 0; i < p.size(); i++)
        result.p[i] *= scalar;
    return result;};

std::size_t Point::dimension() const {
    return p.size();};

std::ostream& operator<<(std::ostream &os, const Point &pt) {
    os << std::fixed << std::setprecision(8);
    os << "(";
    for (std::size_t i = 0; i < pt.dimension(); ++i) {
        os << pt[i];
        if (i + 1 < pt.dimension()) {
            os << ", ";
        }
    }
    os << ")";
    return os;
}