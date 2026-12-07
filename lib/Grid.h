#ifndef PCSC_GRID_H_
#define PCSC_GRID_H_
#include <vector>
#include <initializer_list>
#include <cstddef>
#include "Point.h"

class Grid {
protected:
    std::size_t nx_, ny_, nz_;
    double xmin_, xmax_, ymin_, ymax_, zmin_, zmax_;
    std::size_t dim_;
    std::vector<Point> points_;

public:
    Grid(std::vector<double> bounds, std::vector<std::size_t> N);
    [[nodiscard]] virtual double Jacobian(const Point &p) const;
    virtual ~Grid() = default;
    virtual void BuildGrid();
    [[nodiscard]] Point GetPoint(std::size_t i, std::size_t j = 0, std::size_t k = 0) const;
    [[nodiscard]] virtual Point GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const;
    [[nodiscard]] std::size_t GetNx() const;
    [[nodiscard]] std::size_t GetNy() const;
    [[nodiscard]] std::size_t GetNz() const;
    [[nodiscard]] std::size_t GetDimension() const;
    [[nodiscard]] double GetCellMeasure() const;
};

class Circle : public Grid {
private:
    double radius;
    std::vector<double> center;

public:
    Circle(std::vector<double> coords, std::vector<size_t> N, double r);
    Point GetCellCenter(std::size_t i, std::size_t j, std::size_t k) const override;
    double Jacobian(const Point &p) const override;
    void BuildGrid() override;
};


#endif //PCSC_GRID_H_
