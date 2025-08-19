{
  nixutils,
  sweepDrv,
  ...
}:

let
  argLists = nixutils.run.defaultBuildArgs // {
    iterative = [ true false ];

    graphPars = nixutils.zipArgs {
      n       = [ 10 50 100 500 1000 5000 10000 50000 100000 500000 1000000 ];
      # computed with python: m = [ math.ceil(2 * x * math.log(x, 2)) for x in n ]
      m       = [ 45 565 1329 8966 19932 122878 265755 1560965 3321929 18931569 39863138 ];
    };
    program = [ "fastgraph" "bgl" "igraph" "leda" "ogdf" "c" ];
    seed    = [ 1 2 3 4 42 ];
  };
in

nixutils.run.mkParameterSweep sweepDrv {
  inherit argLists;
  script = ''
    ulimit -s unlimited
    # should not be required anymore
    #n=$(echo $input | cut -f1 -d\" \")
    #m=$(echo $input | cut -f2 -d\" \")
    echo "Running $n (m=$m) for ($program,$optlevel,$march,$mtune,$fastmath,$iterative,$comp)"
    runtime=$(OPENBLAS_NUM_THREADS=1 $drv/bin/fastgraph-dfs $program $n $m $seed)
    # echo "lib,O,march,mtune,fastmath,iterative,comp,n,m,t" > $out
    echo "$program,$optlevel,$march,$mtune,$fastmath,$iterative,$compiler,$n,$m,$runtime" >> $out
  '';
  aggFn = nixutils.run.csvMerge;
}
