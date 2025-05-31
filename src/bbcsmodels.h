#ifndef BBCSMODELS_H
#define BBCSMODELS_H

// Bounding Box, Clique and Star netlengths models

#include <vector>
#include "common.h"

Coordinate bounding_box(std::vector<Terminal> const& terminals);

Coordinate clique(std::vector<Terminal> const& terminals);

Coordinate star(std::vector<Terminal> const& terminals);

#endif /*BBCSMODELS_H */