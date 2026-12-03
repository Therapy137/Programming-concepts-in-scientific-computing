#ifndef GENERATED_DOMAIN_H
#define GENERATED_DOMAIN_H

#include "Grid.h"
#include <memory>
#include <vector>

inline std::vector<std::unique_ptr<Grid>> createGrid() {std::vector<std::unique_ptr<Grid>> grids; 
grids.push_back(std::make_unique<Circle>(std::vector<double>{0.000000, 0.000000}, std::vector<std::size_t>{100, 100}, 2.000000));

grids.push_back(std::make_unique<Grid>(std::vector<double>{-10.000000, -5.000000, -20.000000, -15.000000}, std::vector<size_t>{100, 100}));

return grids; 
}
#endif
