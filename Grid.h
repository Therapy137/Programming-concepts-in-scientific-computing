#ifndef MYPROJECT_GRID_H
#define MYPROJECT_GRID_H
#include <vector>
#include <initializer_list>
#include <cstddef>
#include "Point.h"

class Grid {
protected:
    std::size_t nx, ny, nz;
    double xmin, xmax, ymin, ymax, zmin, zmax;
    std::size_t dim;
    std::vector<Point> points;
public:
    Grid(std::initializer_list<double> bounds, std::initializer_list<std::size_t> N);
    virtual double jacobian(const Point &p) const;
    virtual ~Grid() = default;
    virtual void buildGrid();
    Point getPoint(std::size_t i, std::size_t j=0, std::size_t k=0) const;
    virtual Point getCellCenter(std::size_t i, std::size_t j =0, std::size_t k=0) const;
    std::size_t getNx() const;
    std::size_t getNy() const;
    std::size_t getNz() const;
    std::size_t getDimension() const;
    double getCellMeasure() const ;

};

class Circle : public Grid {
private:
    double radius;
    std::vector<double> center;
public:
    Circle(std::initializer_list<double> coords,std::initializer_list<size_t> N, double r);
    Point getCellCenter(std::size_t i,std::size_t j = 0, std::size_t k = 0) const override;
    double jacobian(const Point& p) const override;
    void buildGrid() override;
    void affiche() const;
};


#endif //MYPROJECT_GRID_H
