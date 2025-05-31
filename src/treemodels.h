#ifndef TREEMODELS_H
#define TREEMODELS_H

// Minimum spanning tree and Steiner tree approximation netlengths models

#include <vector>
#include "common.h"

Coordinate spanning_tree(std::vector<Terminal> const& terminals);

Coordinate steiner_tree(std::vector<Terminal> const& terminals);

#endif /*TREEMODELS_H */