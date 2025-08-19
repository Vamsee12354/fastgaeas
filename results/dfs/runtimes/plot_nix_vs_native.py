import sys
import pandas as pd
import matplotlib.pyplot as plt


bgl = pd.read_csv("local/bgl.out")
ogdf = pd.read_csv("local/ogdf.out")
leda = pd.read_csv("local/leda.out")
fastgraph = pd.read_csv("local/fastgraph.out")
igraph = pd.read_csv("local/igraph.out")

bgl_native = pd.read_csv("local_native/bgl.out")
igraph_native = pd.read_csv("local_native/igraph.out")
ogdf_native = pd.read_csv("local_native/ogdf.out")
fastgraph_native = pd.read_csv("local_native/fastgraph.out")



for label, df in [("boost::graph", bgl), ("OGDF", ogdf), ("fastGraph", fastgraph), ("igraph", igraph), ("LEDA", leda), ("boost::graph native", bgl_native), ("igraph native", igraph_native), ("OGDF native", ogdf_native), ("fastGraph native", fastgraph_native)]:
    print(df)
    df.plot(x=1, y=2, ax=plt.gca(), label=label, logy=True, logx=True)

plt.show()
