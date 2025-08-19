import sys
from pprint import pprint
import pandas as pd

df = pd.read_csv(sys.argv[1])

grouped = df.groupby(['lib', 'O', 'march', 'mtune', 'fastmath', 'iterative', 'comp'])['t'].sum().reset_index()

# Find the rows with the smallest sum of 't' for each combination of 'lib', 'iterative', 'comp'
smallest_sums = (
    grouped.loc[
        grouped.groupby(['lib', 'iterative', 'comp'])['t'].idxmin()
    ]
)

# Find overall best for each library including choice for compiler and implementation
best = (
    smallest_sums.loc[
        smallest_sums.groupby(['lib'])['t'].idxmin()
    ]
)
second = (
    grouped.groupby(['lib'])
    .apply(lambda g: g.nsmallest(2, 't').iloc[1] if len(g) > 1 else None)
    .dropna()
    .reset_index(drop=True)
)

print(grouped.to_string(index=False))
print(smallest_sums.to_string(index=False))
print(best.to_string(index=False))
print(second.to_string(index=False))