#include "Integration.h"
#include <stdexcept>

// Constructeur
Integration::Integration(const Grid &g, const Functions &f)
    : grid_(g), func_(f) {
}

// Méthode du point milieu
Point Midpoint::Integrate() const {
    size_t nx = grid_.GetNx();
    size_t ny = (grid_.GetDimension() >= 2) ? grid_.GetNy() : 1;
    size_t nz = (grid_.GetDimension() >= 3) ? grid_.GetNz() : 1;
    Point sum = func_.evaluate(grid_.GetCellCenter(0, 0, 0));
    sum = sum * 0.0;
    for (size_t k = 0; k < nz; k++) {
        for (size_t j = 0; j < ny; j++) {
            for (size_t i = 0; i < nx; i++) {
                Point center = grid_.GetCellCenter(i, j, k);
                sum = sum + func_.evaluate(center) * grid_.Jacobian(center);
            }
        }
    }
    return sum * grid_.GetCellMeasure();
}

// Méthode des trapèzes
Point Trapezoidal::Integrate() const {
    size_t nx = grid_.GetNx();
    size_t ny = (grid_.GetDimension() >= 2) ? grid_.GetNy() : 1;
    size_t nz = (grid_.GetDimension() >= 3) ? grid_.GetNz() : 1;
    Point sum = func_.evaluate(grid_.GetCellCenter(0, 0, 0));
    sum = sum * 0.0;
    for (size_t k = 0; k < nz; k++) {
        for (size_t j = 0; j < ny; j++) {
            for (size_t i = 0; i < nx; i++) {
                if (grid_.GetDimension() == 1) {
                    sum = sum + (func_.evaluate(grid_.GetPoint(i)) * grid_.Jacobian(grid_.GetPoint(i))
                                 + func_.evaluate(grid_.GetPoint(i + 1)) * grid_.Jacobian(grid_.GetPoint(i + 1))) * 0.5;
                } else if (grid_.GetDimension() == 2) {
                    sum = sum + (func_.evaluate(grid_.GetPoint(i, j)) * grid_.Jacobian(grid_.GetPoint(i, j))
                                 + func_.evaluate(grid_.GetPoint(i + 1, j)) * grid_.Jacobian(grid_.GetPoint(i + 1, j))
                                 + func_.evaluate(grid_.GetPoint(i, j + 1)) * grid_.Jacobian(grid_.GetPoint(i, j + 1))
                                 + func_.evaluate(grid_.GetPoint(i + 1, j + 1)) * grid_.Jacobian(
                                     grid_.GetPoint(i + 1, j + 1))) * 0.25;
                } else {
                    sum = sum + (func_.evaluate(grid_.GetPoint(i, j, k)) * grid_.Jacobian(grid_.GetPoint(i, j, k))
                                 + func_.evaluate(grid_.GetPoint(i + 1, j, k)) * grid_.Jacobian(grid_.GetPoint(i + 1, j, k))
                                 + func_.evaluate(grid_.GetPoint(i, j + 1, k)) * grid_.Jacobian(grid_.GetPoint(i, j + 1, k))
                                 + func_.evaluate(grid_.GetPoint(i + 1, j + 1, k)) * grid_.Jacobian(
                                     grid_.GetPoint(i + 1, j + 1, k))
                                 + func_.evaluate(grid_.GetPoint(i, j, k + 1)) * grid_.Jacobian(grid_.GetPoint(i, j, k + 1))
                                 + func_.evaluate(grid_.GetPoint(i + 1, j, k + 1)) * grid_.Jacobian(
                                     grid_.GetPoint(i + 1, j, k + 1))
                                 + func_.evaluate(grid_.GetPoint(i, j + 1, k + 1)) * grid_.Jacobian(
                                     grid_.GetPoint(i, j + 1, k + 1))
                                 + func_.evaluate(grid_.GetPoint(i + 1, j + 1, k + 1)) * grid_.Jacobian(
                                     grid_.GetPoint(i + 1, j + 1, k + 1))) * 0.125;
                }
            }
        }
    }
    return sum * grid_.GetCellMeasure();
}

// Méthode des trapèzes
Point Simpson::Integrate() const {
    size_t nx = grid_.GetNx();
    size_t ny = (grid_.GetDimension() >= 2) ? grid_.GetNy() : 1;
    size_t nz = (grid_.GetDimension() >= 3) ? grid_.GetNz() : 1;
    Point sum = func_.evaluate(grid_.GetCellCenter(0, 0, 0)) * 0.0;
    if (nx % 2 != 0 || (grid_.GetDimension() >= 2 && ny % 2 != 0) || (grid_.GetDimension() >= 3 && nz % 2 != 0)) {
        throw std::invalid_argument("Le nombre de subdivisions doit etre pair pour Simpson.");
    }

    // Note: <= nx, <= ny, <= nz so the upper boundary weights (wi = 1) are included
    size_t max_k = (grid_.GetDimension() >= 3) ? nz : 0;
    size_t max_j = (grid_.GetDimension() >= 2) ? ny : 0;

    for (size_t k = 0; k <= max_k; k++) {
        for (size_t j = 0; j <= max_j; j++) {
            for (size_t i = 0; i <= nx; i++) {
                double wi = (i == 0 || i == nx) ? 1.0 : (i % 2 == 1 ? 4.0 : 2.0);
                double wj = (grid_.GetDimension() < 2 || j == 0 || j == ny) ? 1.0 : (j % 2 == 1 ? 4.0 : 2.0);
                double wk = (grid_.GetDimension() < 3 || k == 0 || k == nz) ? 1.0 : (k % 2 == 1 ? 4.0 : 2.0);
                sum = sum + func_.evaluate(grid_.GetPoint(i, j, k)) * (
                          grid_.Jacobian(grid_.GetPoint(i, j, k)) * wi * wj * wk);
            }
        }
    }

    double factor = grid_.GetCellMeasure() / 3.0;
    if (grid_.GetDimension() >= 2) factor /= 3.0;
    if (grid_.GetDimension() >= 3) factor /= 3.0;
    return sum * factor;
}
