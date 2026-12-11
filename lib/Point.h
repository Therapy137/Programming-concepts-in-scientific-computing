#ifndef PCSC_POINT_H_
#define PCSC_POINT_H_
#include <initializer_list>
#include <iostream>
#include <vector>

/**
 * @brief A class that enables multi-dimensional computations
 *
 * Allows performing calculations with vectors of doubles, such as +, -, or scalar multiplication.
 * Unsurprisingly, a point is a vector in a given dimension
 */
class Point {
private:
    std::vector<double> p_; ///< Values of the point
public:
    double operator[](std::size_t i) const; ///< Access to the element at index i
    /** @brief Initializes the vector
     *
     * @param values Vector of values {x,y,z}
     * @return Value at this index
     */
    Point(std::initializer_list<double> values);
    /**@brief Allows adding two vectors
     *
     * @param other Other #Point
     * @return Element-wise sum of the two points
     */
    Point operator+(const Point &other) const;

    /**@brief Allows subtracting two vectors
     *
     * @param other Other point
     * @return Element-wise difference
     */
    Point operator-(const Point &other) const;

    /**@brief Multiplies each value by a scalar
     *
     * @param scalar Value to multiply by
     * @return P*scalar
     */
    Point operator*(double scalar) const;
    std::size_t Dimension() const; ///< Returns the dimension of the point
};
std::ostream& operator<<(std::ostream &os, const Point &pt);
#endif //PCSC_POINT_H_