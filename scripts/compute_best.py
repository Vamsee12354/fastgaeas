import sys
import pprint
import pandas as pd

df = pd.read_csv(sys.argv[1])

best = pd.concat([group[group.t <= group.t.min() + group.t.min() * 0.01] for _, group in df.groupby(['lib', 'iterative', 'comp', 'n'])])
result = best[['lib', 'iterative', 'comp', 'n', 'm', 'O', 'march', 'mtune', 'fastmath', 't']]

counts = {}

for lib in [ "fastgraph", "leda", "ogdf", "bgl", "igraph", "c" ]:
    counts[lib] = {}
    for iterative in [ 0, 1 ]:
        iterative_key = "iterative" if iterative else "recursive"
        counts[lib][iterative_key] = {}
        for comp in [ "gcc", "clang" ]:
            counts[lib][iterative_key][comp] = {}
            filtered = result[(result['lib'] == lib) & (result['iterative'] == iterative) & (result['comp'] == comp)]
            for opt in [ "s", "1", "2", "3" ]:
                counts[lib][iterative_key][comp][opt] = filtered[filtered['O'] == opt].shape[0]
            for march in [ 0, 1 ]:
                counts[lib][iterative_key][comp][f"march={'native' if march else 'x86-64'}"] = filtered[filtered['march'] == march].shape[0]
            for mtune in [ 0, 1 ]:
                counts[lib][iterative_key][comp][f"mtune={'native' if mtune else 'generic'}"] = filtered[filtered['mtune'] == mtune].shape[0]
            for fastmath in [ 0, 1 ]:
                counts[lib][iterative_key][comp]["fastmath" if fastmath else "no fastmath"] = filtered[filtered['fastmath'] == fastmath].shape[0]
            best_combination = sorted([(data.shape[0], label) for label, data in filtered.groupby(['O', 'march', 'mtune', 'fastmath'])])[::-1]
            counts[lib][iterative_key][comp]["best_combination"] = best_combination

pprint.pprint(counts)