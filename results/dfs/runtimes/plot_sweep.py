import sys
import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv(sys.argv[1])
colors = {
    "fastgraph": "green",
    "leda": "blue",
    "ogdf": "cyan",
    "igraph": "grey",
    "bgl": "black",
    "c": "orange",
}
line_styles = {
    "1": "--",
    "2": "-.",
    "3": "-",
    "0": ":",
    "s": ":"
}
line_widths = {
    "1": 1,
    "2": 1,
    "3": 1,
    "0": 1,
    "s": 3,
}
# print(df)

for label, df in df.groupby(['lib', 'O', 'march', 'mtune', 'fastmath', 'comp']):
    df.plot(x='m', y='t', loglog=True, ax=plt.gca(), label=label, color=colors[label[0]], ls=line_styles[label[1]], lw=line_widths[label[1]])

plt.show()
