import sys
import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv(sys.argv[1])
target = sys.argv[2]

colors = {
    (0, 0, 0): "black",
    (0, 0, 1): "blue",
    (0, 1, 0): "green",
    (0, 1, 1): "cyan",
    (1, 0, 0): "red",
    (1, 0, 1): "magenta",
    (1, 1, 0): "yellow",
    (1, 1, 1): "grey"
}
line_styles = {
    "1": "--",
    "2": "-.",
    "3": "-",
    "s": ":"
}
line_widths = {
    "gcc": 1,
    "clang": 3
}

for label, df in df[df['lib'] == target].groupby(['O', 'march', 'mtune', 'fastmath', 'comp']):
    color = colors[(label[1], label[2], label[3])]
    df.plot(x='m', y='t', loglog=True, ax=plt.gca(), label=label, color=color, ls=line_styles[label[0]], lw=line_widths[label[4]])

plt.show()
