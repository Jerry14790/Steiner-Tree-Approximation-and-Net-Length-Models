#include <iostream>
#include "treemodels.h"

Coordinate spanning_tree(std::vector<Terminal> const& terminals) {
  if (terminals.empty()) {
    return 0;
  }
  std::cerr << "Spanning tree not implemented, returning number of terminals" << std::endl;
  return static_cast<Coordinate>(terminals.size());
}

Coordinate steiner_tree(std::vector<Terminal> const& terminals) {
  std::cerr << "Steiner tree not implemented, returning number of terminals" << std::endl;
  return static_cast<Coordinate>(terminals.size());
}

