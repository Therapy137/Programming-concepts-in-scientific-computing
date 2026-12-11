#ifndef PCSC_INTEGRATION_H_
#define PCSC_INTEGRATION_H_

#include "Grid.h"
#include "Functions.h"

/**
 * @brief Virtual class used to define functions / values common to all integration types
 */
class Integration {
protected:
    const Grid &grid_; ///< Integration domain
    const Functions &func_; ///< Integrand
public:
    /**@brief Initializes @ref grid_ and @ref func_
     *
     * @param g Domain #Grid
     * @param f Function to integrate #Functions
     */
    Integration(const Grid &g, const Functions &f);
    virtual ~Integration() = default;
    virtual Point Integrate() const =0;
};

/**
 * @brief Class that performs integration using the Midpoint method
 */
class Midpoint : public Integration {
public:
    using Integration::Integration;

    /**@brief Computation of the integral
     *
     * Evaluates the function at the center of each cell and multiplies by the Jacobian at each point. Finally,
     * multiplies by the cell measure.
     *
     * @return Integral of @ref func_ over the domain @ref grid_ as a @ref Point
     */
    Point Integrate() const override;
};
/**
 * @brief Class that performs integration using the Trapezoidal method
 */
class Trapezoidal : public Integration {
public:
    using Integration::Integration;

    /**@brief Computation of the integral
     *
     * In 1D, this is the average value of the endpoints of each cell.
     * En 2D and 3D, evaluates the function at each cell vertex and multiplies by the Jacobian @ref Grid::Jacobian. There are thus
     * 4 evaluations in 2D and 8 in 3D. Then multiplies the sum by the size of each cell.
     * @return Integral of @ref func_ over the domain @ref grid_ as a @ref Point
     */
    Point Integrate() const override;
};
/**
 * @brief Class that performs integration using Simpson's rule (Cavalieri-Simpson method)
 */
class Simpson : public Integration {
public:
    using Integration::Integration;

    /**@brief Computation of the integral
     *
     * Uses the composite Simpson's rule (1-4-2-4-...-1) in each dimension, weighting
     * each point according to its position in the grid. If the point is on the domain boundary the weight is 1, if it is even it is 4, otherwise 2.
     * Also multiplies by the Jacobian #Grid::Jacobian and then by the size of each cell, divided by a dimension-dependent factor (3 in 1D, 9 in 2D, and 27 in 3D).
     *
     * @return Integral of @ref func_ over the domain @ref grid_ as a @ref Point
     */
    Point Integrate() const override;
};

#endif //PCSC_INTEGRATION_H_