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
  // Find the min and max x and y coordinates => O(n)
  for (const auto& terminal : terminals) {
    if (terminal.x < min_x) min_x = terminal.x;
    if (terminal.x > max_x) max_x = terminal.x;
    if (terminal.y < min_y) min_y = terminal.y;
    if (terminal.y > max_y) max_y = terminal.y;
  }
  return max_x - min_x + max_y - min_y;
}

Coordinate clique_naive(std::vector<Terminal> const& terminals){
  // Naive implementation of clique netlength.
  if (terminals.empty()) {
    return 0;
  }

  // Need large enough data type for large instances
  std::size_t total_length = 0;

  for (std::size_t i = 0; i < terminals.size()-1; ++i) {
    for (std::size_t j = i + 1; j < terminals.size(); ++j) {
      // Calculate the distance between terminal i and j
      Coordinate dx = terminals[i].x - terminals[j].x;
      Coordinate dy = terminals[i].y - terminals[j].y;
      total_length += std::abs(dx) + std::abs(dy);
    }
  }

  // Divide by size-1 for scaling
  return total_length / (terminals.size() - 1);
}

Coordinate clique(std::vector<Terminal> const& terminals){
  if (terminals.empty()) {
    return 0;
  }
  // Clique netlength is the sum of distances between all pairs of terminals.
  // Divided by size-1 for scaling

  // First create a vector of x and y coordinates => O(n)
  std::vector<Coordinate> x_coords;
  std::vector<Coordinate> y_coords;
  x_coords.reserve(terminals.size());
  y_coords.reserve(terminals.size());
  for (const auto& terminal : terminals) {
    x_coords.push_back(terminal.x);
    y_coords.push_back(terminal.y);
  }

  // Sort each coordinate vector => O(n log n)
  std::sort(x_coords.begin(), x_coords.end());
  std::sort(y_coords.begin(), y_coords.end());

  // Need large enough data type for large instances
  std::size_t total_length = 0;

  // Add each distance x(i) - x(i-1) mutliplied by i*(size-i) to the total length
  // Same for y coordinates => O(n)
  for (std::size_t i = 1; i < terminals.size(); ++i) {
    total_length += (x_coords[i] - x_coords[i - 1]) * i * (terminals.size() - i);
    total_length += (y_coords[i] - y_coords[i - 1]) * i * (terminals.size() - i);
  }

  // Divide by size-1 for scaling
  return total_length / (terminals.size() - 1);
}

Coordinate star(std::vector<Terminal> const& terminals){
  if (terminals.empty()) {
    return 0;
  }
  // Star netlength is the sum of distances from a central point to all other terminals.
  // The central point is the median of each coordinates.

  // First create a vector of x and y coordinates => O(n)
  std::vector<Coordinate> x_coords;
  std::vector<Coordinate> y_coords;
  x_coords.reserve(terminals.size());
  y_coords.reserve(terminals.size());
  for (const auto& terminal : terminals) {
    x_coords.push_back(terminal.x);
    y_coords.push_back(terminal.y);
  }

  // Sort each coordinate vector => O(n log n)
  std::sort(x_coords.begin(), x_coords.end());
  std::sort(y_coords.begin(), y_coords.end());


  // Find the median of each coordinate vector

  // Case of odd number of terminals
  Coordinate median_x = x_coords[x_coords.size() / 2];
  Coordinate median_y = y_coords[y_coords.size() / 2];
  if (x_coords.size() % 2 == 0) {
    // If even, take the average of the two middle values
    median_x = (x_coords[x_coords.size() / 2 - 1] + x_coords[x_coords.size() / 2]) / 2;
    median_y = (y_coords[y_coords.size() / 2 - 1] + y_coords[y_coords.size() / 2]) / 2;
  }

  // Need large enough data type for large instances
  std::size_t total_length = 0;

  // Calculate the distance from the median to each terminal => O(n)
  for (const auto& terminal : terminals) {
    Coordinate dx = terminal.x - median_x;
    Coordinate dy = terminal.y - median_y;
    total_length += std::abs(dx) + std::abs(dy);
  }

  return total_length;
}

