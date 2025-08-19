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
  pname = "fastgraph-scc";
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

  ninjaFlags = [ "scc" ];

  installPhase = ''
    mkdir -p $out/bin
    cp -L *_scc $out/bin/
    echo "#!/bin/bash" > $out/bin/fastgraph-scc
    echo "\"$out/bin/\$1_scc\" \"\''${@:2}\"" >> $out/bin/fastgraph-scc
    chmod +x $out/bin/fastgraph-scc
  '';

  passthru.rebuildWith = {
    # inherit stdenv;

    hardeningDisable = [ "all" ];

    cmakeFlags = [
      "-DOPT_FLAG=${ optlevel }"
      "-DARCH_FLAG=${ if march then "native" else "x86-64" }"
      "-DTUNE_FLAG=${ if mtune then "native" else "generic" }"
      "-DDFS_ITERATIVE:BOOL=${ if iterative then "ON" else "OFF" }"
      "-DFAST_MATH:BOOL=${ if fastmath then "ON" else "OFF" }"
    ]; 

    env.NIX_ENFORCE_NO_NATIVE = 0;
  };

}