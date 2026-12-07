#include <stdexcept>
#include <iomanip>

#include "Point.h"

Point::Point(std::initializer_list<double> values) : p_(values) {}
double Point::operator[](std::size_t i) const {
    return p_.at(i);}


Point Point::operator+(const Point &other) const {
    if (p_.size() != other.p_.size())
        throw std::invalid_argument("Dimensions incompatibles");
    Point result = *this;
    for (std::size_t i = 0; i < p_.size(); i++)
        result.p_[i] += other.p_[i];
    return result;}

Point Point::operator-(const Point &other) const {
    if (p_.size() != other.p_.size())
        throw std::invalid_argument("Dimensions incompatibles");
    Point result = *this;
    for (size_t i = 0; i < p_.size(); i++)
        result.p_[i] -= other.p_[i];
    return result;}

Point Point::operator*(double scalar) const {
    Point result = *this;
    for (size_t i = 0; i < p_.size(); i++)
        result.p_[i] *= scalar;
    return result;}

std::size_t Point::Dimension() const {
    return p_.size();}

std::ostream& operator<<(std::ostream &os, const Point &pt) {
    os << std::fixed << std::setprecision(8);
    os << "(";
    for (std::size_t i = 0; i < pt.Dimension(); ++i) {
        os << pt[i];
        if (i + 1 < pt.Dimension()) {
            os << ", ";
        }
    }
    os << ")";
    return os;
}
