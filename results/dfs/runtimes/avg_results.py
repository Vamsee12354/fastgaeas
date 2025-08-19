import sys
import pandas as pd

df = pd.read_csv(sys.argv[1])

averaged = df.groupby(['lib', 'O', 'march', 'mtune', 'fastmath', 'iterative', 'comp', 'n', 'm'])['t'].agg('mean')

averaged.to_csv(sys.argv[2])