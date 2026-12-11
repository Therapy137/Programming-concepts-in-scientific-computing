#ifndef PCSC_GENERATED_DOMAINS_H_
#define PCSC_GENERATED_DOMAINS_H_

#include "lib/Grid.h"
#include <memory>
#include <vector>

inline std::vector<std::unique_ptr<Grid>> CreateGrid() {std::vector<std::unique_ptr<Grid>> grids; 
grids.push_back(std::make_unique<Grid>(std::vector<double>{-1.000000, 1.000000, -1.000000, 1.000000, -1.000000, 1.000000}, std::vector<size_t>{200, 200, 200}));

return grids; 
}
#endif //PCSC_GENERATED_DOMAINS_H_
