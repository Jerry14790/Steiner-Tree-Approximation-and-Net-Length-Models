#include <iostream>
#include "treemodels.h"

// Union-Find (Disjoint Set) class for Kruskal's algorithm
// This class is used to keep track of connected components
// WARNING : Not the best implementation
class UnionFind {
public:
  std::vector<int> parent;

  // Constructor to initialize parent
  UnionFind(int size) {
    parent.resize(size);
    for (int i = 0; i < size; i++) {
      // Initialize each node to be its own parent
      parent[i] = i;
    }
  }

  // Find function => O(n) in the worst case
  int find(int i) {
    // Find representative for this i
    if (parent[i] == i) {
      return i;
    }
    return find(parent[i]);
  }

  // Union function (called join because union is a keyword in C++) => O(n) in the worst case
  void join(int u, int v) {
    parent[find(u)] = find(v);
  }
};

// edge are a pair of endpoints and an positive integer cost
using edge = std::pair<std::pair<std::size_t, std::size_t>, std::size_t>;
bool edge_comp(edge a, edge b) {
  return a.second < b.second; // Compare edges by cost
}

int spanning_tree(std::vector<Terminal> const& terminals) {
  if (terminals.empty()) {
    return 0;
  }
  // Using Kruskal's algorithm

  // First we compute all edges cost between terminals => O(n^2)
  std::vector<edge> edges;
  edges.reserve(terminals.size() * (terminals.size() - 1) / 2);
  for (std::size_t i = 0; i < terminals.size() - 1; i++) {
    for (std::size_t j = i + 1; j < terminals.size(); j++) {
      // Calculate the cost of the edge
      std::size_t edge_cost = std::abs(terminals[i].x - terminals[j].x) +
                       std::abs(terminals[i].y - terminals[j].y);
      edges.emplace_back(std::make_pair(i, j), edge_cost);
    }
  }

  // Sort edges by cost => O(n^2 log n)
  std::sort(edges.begin(), edges.end(), edge_comp);

  // Initialize Union-Find structure
  UnionFind uf(terminals.size());
  int total_length = 0;

  // Iterate through edges and add them to the spanning tree
  std::size_t num_edges = 0;
  // We need to add n-1 edges to connect n terminals => O(n)
  for (std::size_t i = 0; i < terminals.size() - 1; i++) {
    int repr_u = 0, repr_v = 0;
    // Find the first edge that connects two different components
    while (repr_u == repr_v) {
      // TODO : check if we can call that a O(n^2) since uf.find is O(n) and we iterate over O(n^2) edges
      // (the for loop is O(n) but the while loop add some complexity)
      repr_u = uf.find(edges[num_edges].first.first);
      repr_v = uf.find(edges[num_edges].first.second);
      num_edges++;
    }
    // Join the two components
    uf.join(repr_u, repr_v);
    // Add the cost of the edge
    total_length += edges[num_edges].second;
  }

  return total_length;
}

int steiner_tree(std::vector<Terminal> const& terminals) {
  if (terminals.empty()) {
    return 0;
  }
  return -1;
}

