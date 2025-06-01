#include <iostream>
#include "treemodels.h"

Coordinate spanning_tree(std::vector<Terminal> const& terminals) {
  if (terminals.empty()) {
    return 0;
  }
  return -1;
}

Coordinate steiner_tree(std::vector<Terminal> const& terminals) {
  if (terminals.empty()) {
    return 0;
  }
  return -1;
}

