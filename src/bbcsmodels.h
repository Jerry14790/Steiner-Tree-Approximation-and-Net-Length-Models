#ifndef BBCSMODELS_H
#define BBCSMODELS_H

// Bounding Box, Clique and Star netlengths models

#include <vector>
#include "common.h"

int bounding_box(std::vector<Terminal> const& terminals);

double clique(std::vector<Terminal> const& terminals);

int star(std::vector<Terminal> const& terminals);

#endif /*BBCSMODELS_H */