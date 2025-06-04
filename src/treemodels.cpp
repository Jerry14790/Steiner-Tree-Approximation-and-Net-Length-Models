#include <iostream>
#include "treemodels.h"
#include <limits.h>
#include <unordered_set>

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

int kruskal_st(std::vector<Terminal> const& terminals) {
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

//Command fo l1 dist
int l1_dist(Terminal t1, Terminal t2) {
  return std::abs(t1.x - t2.x) + std::abs(t1.y - t2.y);
}

// Find min distance vertex for prims. Returns min distance and vertex. 
std::pair<int, int> min_dist_vertex (std::vector<int>& distances) {
  int min_dist = INT_MAX;
  int min_dist_idx = -1;
  for (std::vector<int>::size_type i = 0; i < distances.size(); i++) {
    int d = distances[i];
    if ((d >= 0) and  (d < min_dist)) {
      min_dist = d;
      min_dist_idx = i;
    }
  }
  return std::make_pair(min_dist, min_dist_idx);
}

int prims_st(std::vector<Terminal> const& terminals) {
  std::vector<int> distances(terminals.size());
  // Initialize distances (-1 for first terminal to indicate it is in the tree, 0 for all others)
  distances[0] = -1;
  for (std::vector<int>::size_type i = 1; i < terminals.size(); i++) {
    distances[i] = l1_dist(terminals[0], terminals[i]);
  }

  int MST_length = 0;

  for (std::vector<int>::size_type i = 1; i < terminals.size(); i++){
    // Pair for minimum distance vertex and corresponding index O(n)
    std::pair<int, int> dist_id = min_dist_vertex(distances);
    MST_length += dist_id.first;

    // Mark shortest distance vertex as added
    distances[dist_id.second] = -1;

    // Update distances O(n)
    for (std::vector<int>::size_type i = 0; i < distances.size(); i++) {
      // Set distance to minimum between existing distance and newly added vertex
      distances[i] = std::min(distances[i], l1_dist(terminals[i], terminals[dist_id.second]));
    }
  }
  return MST_length;
}

int spanning_tree(std::vector<Terminal> const& terminals) {
  return prims_st(terminals);
}

//Given a terminal s and a set of edges, this function returns the index of the edge {u,w} which minimizes dist(s, SP{u,w}), this minimum distance, and the steiner point v
std::tuple<int, int, Point> min_dist_edge (std::vector<Edge>& edges, Terminal s) {
  int min_dist = INT_MAX;
  int min_dist_edge_id;
  Point v;
  for (std::size_t i = 0; i < edges.size(); i++) {
    //[x_min, x_max] \times [y_min, y_max] is SP(edges[i]).
    int x_min = std::min(edges[i].first.x, edges[i].second.x); 
    int x_max = std::max(edges[i].first.x, edges[i].second.x); 
    int y_min = std::min(edges[i].first.y, edges[i].second.y); 
    int y_max = std::max(edges[i].first.y, edges[i].second.y);

    v.x = std::max(x_min, std::min(x_max, s.x));
    v.y = std::max(y_min, std::min(y_max, s.y));
    int d = l1_dist(s,v);
    if (d < min_dist){
      min_dist = d;
      min_dist_edge_id = i;
    }
  }
  return std::make_tuple(min_dist_edge_id, min_dist, v);
}

//Add an edge between two points v and w
void add_edge(std::vector<Edge>& edges, Point v, Point w){
  if (!(v.x == w.x && v.y == w.y)){
    edges.push_back(Edge{v, w});
  }
}

// We need to record the edges, unlike in prims_st where we only need to record distances (and in-tree terminals).
int steiner_tree(std::vector<Terminal> const& terminals) {
  // This vector will represent distances from each terminal to the tree Y. Terminals in the tree have distance -1. (0 also works ?)
  std::vector<int> distances(terminals.size());
  distances[0] = -1;
  for (std::size_t i = 1; i < terminals.size(); i++) {
    distances[i] = l1_dist(terminals[0], terminals[i]);
  }

  //We record edges of Y
  std::vector<Edge> edges;

  int SMT_length = 0;
  // The while loop in the assignment sheet executes n-1 times, where n is the number of terminals. So we can use a for loop with n-1 iterations here.
  for (std::size_t i = 1; i < terminals.size(); i++){
    std::pair<int, int> dist_id = min_dist_vertex(distances);
    Terminal s = terminals[dist_id.second];
    if (i == 1) {
      add_edge(edges, terminals[0], s);
      SMT_length += dist_id.first;
      // Update distances O(n)
      for (std::size_t i = 0; i < distances.size(); i++) {
        // Set distance to minimum between existng distance and newly added vertex
        distances[i] = std::min(distances[i], l1_dist(terminals[i], s));
      }
    } else {

      auto min_edge_dist_steinerpoint = min_dist_edge(edges, terminals[dist_id.second]);
      SMT_length += get<1>(min_edge_dist_steinerpoint);
      Edge e = edges[get<0>(min_edge_dist_steinerpoint)];
      Point v = get<2>(min_edge_dist_steinerpoint);
      edges.erase(edges.begin() + get<0>(min_edge_dist_steinerpoint));

      add_edge(edges, e.first, v);
      add_edge(edges, e.second, v);
      add_edge(edges, s, v);
      // edges.push_back(Edge{e.first, v});
      // edges.push_back(Edge{e.second, v});
      // if (!(s.x == v.x && s.y == v.y)){
      //   edges.push_back(Edge{s, v});
      // }

      for (std::size_t i = 0; i < distances.size(); i++) {
        // Update distances
        distances[i] = std::min({distances[i], l1_dist(terminals[i], v), l1_dist(terminals[i], s)});
      }
      // Update distances. Have new points v and s
    }
    //Remove s from S
    distances[dist_id.second] = -1;
  } 
  return SMT_length;
}

