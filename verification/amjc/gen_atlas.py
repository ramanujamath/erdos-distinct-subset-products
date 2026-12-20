# Writes all connected graphs with at most 7 vertices (networkx graph atlas), one per line:
#   n m u1 v1 u2 v2 ...
# Usage: python3 gen_atlas.py > atlas_conn.txt   (requires networkx)
import networkx as nx
from networkx.generators.atlas import graph_atlas_g
for G in graph_atlas_g():
    if G.number_of_nodes() >= 1 and nx.is_connected(G):
        print(G.number_of_nodes(), G.number_of_edges(), " ".join(f"{u} {v}" for u, v in G.edges()))
