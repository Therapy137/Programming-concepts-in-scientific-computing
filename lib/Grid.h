#ifndef PCSC_GRID_H_
#define PCSC_GRID_H_
#include <vector>
#include <initializer_list>
#include <cstddef>
#include "Point.h"

/**
 * @brief Class that defines a "rectangular" domain, corresponding to the Cartesian
 * product of intervals in R.
 *
 * Grid is defined as a domain with a minimum value, a maximum value, and a number
 * of subdivisions in each dimension.
 */

class Grid {
protected:
    std::size_t nx_, ny_, nz_; ///< Number of subdivisions in each dimension
    double xmin_, xmax_, ymin_, ymax_, zmin_, zmax_; ///< Minimum / maximum values in each dimension
    std::size_t dim_; ///< Dimension of the domain, from 1 to 3
    std::vector<Point> points_; ///< Vector storing the coordinates of each point

public:
    /**
     *
     * @param bounds Interval boundaries, e.g., in 2D [0,20] X [-5, 10] : {0, 20, -5, 10}
     * @param N Number of subdivisions per interval
     *
     *@brief Initializes a domain with dimension equal to the length of @ref N and initializes the min/max value of the domain in each dimension.
     *Also builds the grid and creates the @ref points_ vector.
     */
    Grid(std::vector<double> bounds, std::vector<std::size_t> N);
    /**@brief Computes the Jacobian at point p
     *
     * @param p Point p
     * @brief Jacobian at point p
     *
     * @return Computes the Jacobian at point p, which is simply 1 for a rectangular grid.
     */
    virtual double Jacobian(const Point &p) const;
    virtual ~Grid() = default;
    /**
     * @brief Initializes the points according to @ref xmin_, @ref xmax_, @ref nx_, @ref ymin_, ...
     *
     * Iterates over each dimension of the domain.
     */
    virtual void BuildGrid();

    /**
     *@brief Retrieves the coordinates of a grid vertex
     *
     * Does not require providing all 3 coordinates if the domain is 1D or 2D.
     *
     * @param i Index along x
     * @param j Index along y
     * @param k Index along z
     *
     * @return The point with coordinates (x_i, y_i, z_i)
     */
    Point GetPoint(std::size_t i, std::size_t j = 0, std::size_t k = 0) const;

    /**
     * @brief Computes the center of a cell
     *
     * The center is obtained by shifting the point by half an interval (0.5 * h) from the lower vertex
     * @param i Index along x
     * @param j Index along y
     * @param k Index along z
     * @return The point above the index in each dimension
     */
    virtual Point GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const;
    std::size_t GetNx() const; ///< Returns @ref nx_
    std::size_t GetNy() const; ///< Returns @ref ny_
    std::size_t GetNz() const; ///< Returns @ref nz_
    std::size_t GetDimension() const; ///< Returns @ref dim_
    /**
     *@brief Computes the size of a cell
     *
     *
     * @return The size of a cell, i.e., length, area, or volume depending on the dimension
     */
    double GetCellMeasure() const;
};

/**
 * @brief A subclass of @ref Grid representing a ball in 2D or 3D rather than a rectangular domain
 *
 * Works broadly like @ref Grid, except that the domain is a rectangle with r as the first coordinate, theta
 * as the second, and phi as the third. A change of coordinates is therefore required, which explains the presence of a Jacobian.
 * This class is implemented in 2 or 3 dimensions.
 */
class Circle : public Grid {
private:
    double radius_; ///< Radius of the domain
    std::vector<double> center_; ///< Center of the domain

public:
    /**
     * @brief Creates a Ball with center @ref coords, radius @ref r, and subdivisions @ref N
     *
     * The points range: in the first dimension from 0 to @ref radius_, in the second from 0 to 2*pi. In the case of a
     * 3rd dimension, they range from 0 to pi. It is therefore a @ref Grid with dimensions [0, r] X [0, 2pi] X [0, pi].
     *
     * @param coords Coordinates of the center
     * @param N Number of subdivisions in each direction
     * @param r Radius of the ball / disk
     */
    Circle(std::vector<double> coords, std::vector<size_t> N, double r);

    /**
     *@brief Computes the coordinates of the center of the cell at index i,j,k
     *
     * The center is obtained by shifting the point by half an interval (0.5 * h) from the lower vertex
     *
     * @param i Index along x
     * @param j Index along y
     * @param k Index along z
     * @return The coordinates of the cell midpoint
     */
    Point GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const override;

    /**@brief Computes the Jacobian at point p
     *
     * In 2D, the Jacobian equals r and in 3D it equals r^2 sin(theta)
     *
     * @param p Point p
     * @return The value of the Jacobian at point p
     */
    double Jacobian(const Point &p) const override;
    void BuildGrid() override; ///< Builds the grid as described in the #Circle constructor
};


#endif //PCSC_GRID_H_