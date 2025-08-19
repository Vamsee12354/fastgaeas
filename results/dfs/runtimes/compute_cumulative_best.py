import sys
from pprint import pprint
import pandas as pd

df = pd.read_csv(sys.argv[1])
# sums = {}
# #lib,O,march,mtune,fastmath,iterative,comp,n,m,t
# for lib, libdata in df.groupby("lib"):
#     sums[lib] = { }
#     sums[lib]["total"] = 0
#     for label, data in libdata.groupby(["iterative", "comp"]):
#         iterative_key = "iterative" if label[0] else "recursive"
#         sums[lib][label[1]] = {}
#         sums[lib][label[1]][iterative_key] = data.groupby(["O", "march", "mtune", "fastmath"])["t"].sum()

# pprint(sums)

grouped = df.groupby(['lib', 'O', 'march', 'mtune', 'fastmath', 'iterative', 'comp'])['t'].sum().reset_index()

# Find the rows with the smallest sum of 't' for each combination of 'lib', 'iterative', 'comp'
smallest_sums = (
    grouped.loc[
        grouped.groupby(['lib', 'iterative', 'comp'])['t'].idxmin()
    ]
)

best = (
    smallest_sums.loc[
        smallest_sums.groupby(['lib'])['t'].idxmin()
    ]
)

print(grouped.to_string(index=False))
print(smallest_sums.to_string(index=False))
print(best.to_string(index=False))