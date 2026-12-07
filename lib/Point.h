
#ifndef PCSC_POINT_H_
#define PCSC_POINT_H_
#include <initializer_list>
#include <iostream>
#include <vector>

class Point {
private:
    std::vector<double> p_;
public:
    double operator[](std::size_t i) const;
    Point();
    Point(std::initializer_list<double> values);
    Point operator+(const Point &other) const;
    Point operator-(const Point &other) const;
    Point operator*(double scalar) const;
    std::size_t Dimension() const;
};
std::ostream& operator<<(std::ostream &os, const Point &pt);
#endif //PCSC_POINT_H_
