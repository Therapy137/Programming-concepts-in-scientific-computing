#include "Grid.h"
#include <cmath>
#include <vector>
#include <stdexcept>
// Constructeur 1D

Grid::Grid(std::vector<double> bounds, std::vector<std::size_t> N) {
    dim_ = N.size();
    auto b = bounds.begin();
    auto n = N.begin();
    if (dim_ == 1) {
        xmin_ = b[0];
        xmax_ = b[1];
        nx_ = n[0];
        ny_ = 0;
        nz_ = 0;
        ymin_ = ymax_ = 0.0;
        zmin_ = zmax_ = 0.0;
    } else if (dim_ == 2) {
        xmin_ = b[0];
        xmax_ = b[1];
        ymin_ = b[2];
        ymax_ = b[3];
        nx_ = n[0];
        ny_ = n[1];
        nz_ = 0;
        zmin_ = zmax_ = 0.0;
    } else if (dim_ == 3) {
        xmin_ = b[0];
        xmax_ = b[1];
        ymin_ = b[2];
        ymax_ = b[3];
        zmin_ = b[4];
        zmax_ = b[5];
        nx_ = n[0];
        ny_ = n[1];
        nz_ = n[2];
    } else {
        throw std::invalid_argument("Dimension invalide");
    }
    BuildGrid();
}

// Construction automatique du grillage
void Grid::BuildGrid() {
    points_.clear();
    double hx = (xmax_ - xmin_) / nx_;
    double hy = (dim_ >= 2) ? (ymax_ - ymin_) / ny_ : 0.0;
    double hz = (dim_ >= 3) ? (zmax_ - zmin_) / nz_ : 0.0;
    for (size_t k = 0; k <= nz_; k++) {
        for (size_t j = 0; j <= ny_; j++) {
            for (size_t i = 0; i <= nx_; i++) {
                double px = xmin_ + i * hx;
                double py = ymin_ + j * hy;
                double pz = zmin_ + k * hz;
                if (dim_ == 1) points_.push_back(Point{px});
                else if (dim_ == 2)
                    points_.push_back(Point{px, py});
                else
                    points_.push_back(Point{px, py, pz});
            }
        }
    }
}

// Récupérer un sommet
Point Grid::GetPoint(std::size_t i, std::size_t j, std::size_t k) const {
    size_t index = k * (ny_ + 1) * (nx_ + 1) + j * (nx_ + 1) + i;
    return points_.at(index);
}

// Centre d'une cellule
Point Grid::GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const {
    double x = xmin_ + (i + 0.5) * (xmax_ - xmin_) / nx_;
    if (dim_ == 1)
        return Point{x};
    double y = ymin_ + (j + 0.5) * (ymax_ - ymin_) / ny_;
    if (dim_ == 2)
        return Point{x, y};
    double z = zmin_ + (k + 0.5) * (zmax_ - zmin_) / nz_;
    return Point{x, y, z};
}

std::size_t Grid::GetNx() const { return nx_; }
std::size_t Grid::GetNy() const { return ny_; }
std::size_t Grid::GetNz() const { return nz_; }
std::size_t Grid::GetDimension() const { return dim_; }

double Grid::GetCellMeasure() const {
    double hx = (xmax_ - xmin_) / nx_;
    if (dim_ == 1)
        return hx;
    double hy = (ymax_ - ymin_) / ny_;
    if (dim_ == 2)
        return hx * hy;
    double hz = (zmax_ - zmin_) / nz_;
    return hx * hy * hz;
}


Circle::Circle(std::vector<double> coords, std::vector<size_t> N, double r)
    : Grid({0, r, 0, 2 * M_PI, 0, M_PI}, N), radius_(r), center_(coords) { BuildGrid(); }

void Circle::BuildGrid() {
    points_.clear();
    double hr = (xmax_ - xmin_) / nx_;
    double htheta = (ymax_ - ymin_) / ny_;
    double hphi = (dim_ == 3) ? (zmax_ - zmin_) / nz_ : 0.0;
    for (std::size_t k = 0; k <= nz_; k++) {
        for (std::size_t j = 0; j <= ny_; j++) {
            for (std::size_t i = 0; i <= nx_; i++) {
                double r = xmin_ + i * hr;
                double theta = ymin_ + j * htheta;
                if (dim_ == 2) {
                    double px = center_[0] + r * std::cos(theta);
                    double py = center_[1] + r * std::sin(theta);
                    points_.push_back(Point{px, py});
                } else if (dim_ == 3) {
                    double phi = zmin_ + k * hphi;
                    double px = center_[0] + r * std::sin(phi) * std::cos(theta);
                    double py = center_[1] + r * std::sin(phi) * std::sin(theta);
                    double pz = center_[2] + r * std::cos(phi);
                    points_.push_back(Point{px, py, pz});
                }
            }
        }
    }
}

Point Circle::GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const {
    double r = xmin_ + (i + 0.5) * (xmax_ - xmin_) / nx_;
    double theta = ymin_ + (j + 0.5) * (ymax_ - ymin_) / ny_;
    if (dim_ == 2) return Point{center_[0] + r * std::cos(theta), center_[1] + r * std::sin(theta)};
    double phi = zmin_ + (k + 0.5) * (zmax_ - zmin_) / nz_;
    return Point{
        center_[0] + r * std::sin(phi) * std::cos(theta),
        center_[1] + r * std::sin(phi) * std::sin(theta),
        center_[2] + r * std::cos(phi)
    };
}

double Circle::Jacobian(const Point &p) const {
    double dx = p[0] - center_[0];
    double dy = p[1] - center_[1];
    if (dim_ == 2) {
        // |det(J)| = r
        return std::sqrt(dx * dx + dy * dy);
    }
    // In 3D spherical coordinates: |det(J)| = r^2 * sin(phi) = r * sqrt(dx^2 + dy^2)
    double dz = p[2] - center_[2];
    double r = std::sqrt(dx * dx + dy * dy + dz * dz);
    double rho = std::sqrt(dx * dx + dy * dy);
    return r * rho;
}

double Grid::Jacobian(const Point &p) const {
    return 1;
}
