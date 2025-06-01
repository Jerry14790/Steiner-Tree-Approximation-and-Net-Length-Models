#ifndef TREEMODELS_H
#define TREEMODELS_H

// Minimum spanning tree and Steiner tree approximation netlengths models

#include <vector>
#include "common.h"

int spanning_tree(std::vector<Terminal> const& terminals);

int steiner_tree(std::vector<Terminal> const& terminals);

#endif /*TREEMODELS_H */