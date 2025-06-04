import networkx as nx
import sys
import itertools

def parse_input(filename: str):
   with open(filename, "r") as f:
      terminals = [tuple(int(a) for a in l.strip().split()) for l in f.readlines()]
   return terminals

def l1(t1, t2):
   return abs(t1[0] - t2[0]) + abs(t1[1] - t2[1])

def construct_graph(terminals):
   G = nx.Graph()
   
   for t1, t2 in itertools.product(terminals, terminals):
      if t1 == t2:
         continue
      G.add_edges_from([(t1, t2, {"weight": l1(t1, t2)})])
   
   return G

if __name__ == "__main__":
   in_file = sys.argv[1]
   terminals = parse_input(in_file)
   
   G = construct_graph(terminals)
   n = G.number_of_nodes()
   m = G.number_of_edges()
   if ((n * (n-1)) / 2) != m:
      raise Exception("ERROR NOT A COMPLETE GRAPH")

   MST = nx.minimum_spanning_tree(G, algorithm="prim")
   print(MST.size(weight="weight"))
