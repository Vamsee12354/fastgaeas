{
  pkgs,
  lib,
  stdenv,

  leda,
  ogdf,
  igraph,
  boost,

  march ? false,
  mtune ? false,
  optlevel ? "0",
  iterative ? false,
  fastmath ? false,
  ...
}:

let
  fs = lib.fileset;
in
stdenv.mkDerivation {
  pname = "fastgraph-dfs";
  version = "0.0.1";

  src = fs.toSource {
    root = ../..;
    fileset = fs.union (fs.unions [
      ../../CMakeLists.txt
      ../../src
      ../../include
    ]) (fs.maybeMissing ../../cmake.local);
  };

  nativeBuildInputs = with pkgs; [
    cmake
    ninja
  ];
  buildInputs = [
    boost
    leda
    ogdf
    igraph
  ];

  # cmake will use the default values for each define for the normal build, so
  # we do not set cmakeFlags here

  # build dfs target
  ninjaFlags = [ "dfs" ];

  installPhase = ''
    mkdir -p $out/bin
    cp -L *_dfs $out/bin/
    cp -L $src/src/targets/dfs/networkx_dfs.py $out/bin/networkx_dfs
    echo "#!/bin/bash" > $out/bin/fastgraph-dfs
    echo "\"$out/bin/\$1_dfs\" \"\''${@:2}\"" >> $out/bin/fastgraph-dfs
    chmod +x $out/bin/fastgraph-dfs
  '';

  passthru.rebuildWith = {
    # TODO this is probably not necessary, as the stdenv is already part of the
    # override
    # inherit stdenv;

    hardeningDisable = [ "all" ];

    cmakeFlags = [
      "-DOPT_FLAG=${optlevel}"
      "-DARCH_FLAG=${if march then "native" else "x86-64"}"
      "-DTUNE_FLAG=${if mtune then "native" else "generic"}"
      "-DDFS_ITERATIVE:BOOL=${if iterative then "ON" else "OFF"}"
      "-DFAST_MATH:BOOL=${if fastmath then "ON" else "OFF"}"
    ];

    # TODO check if compile flags reach the final build
    # env.NIX_CLAGS_COMPILE = "-fgcc-record-switches";

    env.NIX_ENFORCE_NO_NATIVE = 0;
  };

}
