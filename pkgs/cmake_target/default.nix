{
  pkgs,
  lib,
  stdenv,
  target,
  dependencies ? [ ],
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
  pname = "fastgraph-${target}";
  version = "0.0.1";

  inherit march mtune optlevel iterative fastmath;

  hardeningDisable = [ "all" ];
  
  src = fs.toSource {
    root = ../..;
    fileset = fs.union (fs.unions [ ../../CMakeLists.txt ../../src ../../include]) (fs.maybeMissing ../../cmake.local);
  };

  nativeBuildInputs = with pkgs; [ cmake ninja ];
  buildInputs = dependencies;

  passthru.rebuildWith = {
  cmakeFlags = [
    "-DOPT_FLAG=${ optlevel }"
    "-DARCH_FLAG=${ if march then "native" else "x86-64" }"
    "-DTUNE_FLAG=${ if mtune then "native" else "generic" }"
    "-DDFS_ITERATIVE:BOOL=${ if iterative then "ON" else "OFF" }"
    "-DFAST_MATH:BOOL=${ if fastmath then "ON" else "OFF" }"
  ]; 

    env.NIX_ENFORCE_NO_NATIVE = 0; 
  };
  ninjaFlags = [ "${target}" ];
  installPhase = ''
    mkdir -p $out/bin
    cp -L ${target} $out/bin/fastgraph-${target}
  '';

}