import sys
import pandas as pd
import matplotlib.pyplot as plt

save_plots = len(sys.argv) > 2
df = pd.read_csv(sys.argv[1])

plt.rcParams["pgf.texsystem"] = "lualatex"

colors = {
    "fastgraph": "green",
    "leda": "blue",
    "ogdf": "cyan",
    "igraph": "grey",
    "bgl": "black",
    "c": "orange",
}
line_styles = {
    ("gcc", 0): "--",
    ("gcc", 1): "-",
    ("clang", 0): ":",
    ("clang", 1): "-."
}

df["input_size"] = df['m'] + df['n']

# plot global virtual minimum
virtual_min = df.loc[df.groupby("input_size").t.idxmin()]
virtual_min.plot(x='input_size', y='t', loglog=True, ax=plt.gca(), label="virtual_min", color="red", ls="-")

best_combination = dict()

# for each lib compute the best curve
for lib, lib_df in df.groupby('lib'):
    # find and plot best curve by cumulative runtime
    groups = lib_df.groupby(['comp', 'iterative', 'O', 'march', 'mtune', 'fastmath'])
    best_args = groups.t.sum().idxmin()
    groups.get_group(best_args).plot(x='input_size', y='t', loglog=True, ax=plt.gca(), color=colors[lib], label=lib)

    # compute and plot local virtual minimum
    local_virtual_min = lib_df.loc[lib_df.groupby("input_size").t.idxmin()]
    local_virtual_min.plot(x='input_size', y='t', loglog=True, ax=plt.gca(), color=colors[lib], label="_", linestyle=":")

    # plot the rest of 'em
    for label, group in groups:
        group.plot(x='input_size', y='t', loglog=True, ax=plt.gca(), color=colors[lib], label="_", alpha=0.01)
    
    # save some information for later
    best_combination[lib] = {}
    best_combination[lib]["combination"] = best_args
    best_combination[lib]["time"] = groups.get_group(best_args).t.sum()
    best_combination[lib]["frame"] = groups.get_group(best_args).copy().reset_index(drop=True)

if save_plots:
    plt.savefig(f"{sys.argv[2]}/runtimes.svg", format="svg")
    plt.savefig(f"{sys.argv[2]}/runtimes.pgf", format="pgf")

plt.figure()

for lib in [ "bgl", "ogdf", "leda", "c", "igraph" ]:
    if not lib in best_combination: continue
    speedup = best_combination[lib]["frame"]
    speedup.t = speedup.t / best_combination["fastgraph"]["frame"].t
    speedup.plot(x='input_size', y='t', logx=True, ax=plt.gca(), color=colors[lib], label=lib)

if save_plots:
    plt.savefig(f"{sys.argv[2]}/speedup.svg", format="svg")
    plt.savefig(f"{sys.argv[2]}/speedup.pgf", format="pgf")

if not save_plots:
    plt.show()
