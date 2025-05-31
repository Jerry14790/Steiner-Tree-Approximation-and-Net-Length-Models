#include <iostream>
#include "bbcsmodels.h"

Coordinate bounding_box(std::vector<Terminal> const& terminals){
  if (terminals.empty()) {
    return 0;
  }
  // Bounding box netlength is the half-perimeter of the bounding axis-aligned rectangle :
  // max_x - min_x + max_y - min_y
  Coordinate min_x = terminals[0].x;
  Coordinate max_x = terminals[0].x;
  Coordinate min_y = terminals[0].y;
  Coordinate max_y = terminals[0].y;
  for (const auto& terminal : terminals) {
    if (terminal.x < min_x) min_x = terminal.x;
    if (terminal.x > max_x) max_x = terminal.x;
    if (terminal.y < min_y) min_y = terminal.y;
    if (terminal.y > max_y) max_y = terminal.y;
  }
  return max_x - min_x + max_y - min_y;
}

Coordinate clique(std::vector<Terminal> const& terminals){
  if (terminals.empty()) {
    return 0;
  }
  // Clique netlength is the sum of distances between all pairs of terminals.
  // (Divided by size-1 for scaling)
  // Sort in each coordinate and then ??? to have O(nlog(n)) complexity.
  std::cerr << "Clique not implemented, returning number of terminals" << std::endl;
  return static_cast<Coordinate>(terminals.size());
}

Coordinate star(std::vector<Terminal> const& terminals){
  if (terminals.empty()) {
    return 0;
  }
  // Star netlength is the sum of distances from a central point to all other terminals.
  // In suared version the central point is the mean of the points but here it's not so obvious.
  std::cerr << "Star not implemented, returning number of terminals" << std::endl;
  return static_cast<Coordinate>(terminals.size());
}

