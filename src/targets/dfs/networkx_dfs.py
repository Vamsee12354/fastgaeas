#!/usr/bin/env python3

import igraph as ig
import networkx as nx
import sys
import random
import time

count1 = 0
count2 = 0


def dfs(G, v, T):
    global count1
    global count2
    
    stack = [(v, False)]
    
    while stack:
        v, back = stack.pop()
        if back:
            count2 += 1
            G.nodes[v]["compnum"] = count2
        else:
            count1 += 1
            G.nodes[v]["dfsnum"] = count1
            stack.append((v, True))

            for w in G.neighbors(v):
                if not "dfsnum" in G.nodes[w]:
                    T.append((v, w))
                    stack.append((w, False))

def DFS_NUM(G):
    T = []
    for v in G:
        if not "dfsnum" in G.nodes[v]:
            dfs(G, v, T)
            

if __name__ == "__main__":
    nodes = int(sys.argv[1])
    edges = int(sys.argv[2])
    seed  = int(time.time())
    if len(sys.argv) > 3:
        seed  = int(sys.argv[3])

    random.seed(seed)
    sys.setrecursionlimit = 1000000000000000

    random_g = ig.Graph.Erdos_Renyi(nodes, m=edges)
    G = nx.from_edgelist(random_g.get_edgelist())

    start = time.thread_time_ns()
    dfs_tree = DFS_NUM(G)
    time = time.thread_time_ns() - start
    print(f"{time // 1000}us")

