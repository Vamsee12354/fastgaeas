{
  pkgs,
  lib,
  gccEnv,
  clangEnv,
  ...
}:
let
  defaultBuildArgs = {
    optlevel = [ "1" "2" "3" "s" ];
    march = [ true false ];
    mtune = [ true false ];
    fastmath = [ true false ];
    stdenv = [ gccEnv clangEnv ];
  };
  smallBuildArgs = {
    optlevel = [ "2" ];
    march = [ true false ];
    mtune = [ false ];
    fastmath = [ false ];
    stdenv = [ gccEnv clangEnv ];
  };

  mkRun =
    {
      name ? "result.txt",
      args ? { },
      drv,
      script
    }:
    let
      env = { inherit drv; buildInputs = [ drv ]; } // args;
    in
    pkgs.runCommand name env script;
  
  mkParameterSweep =
    drv:
    {
      name ? "result.txt",
      argLists,
      script,
      aggFn
    }:
    let
      # arglist might be nested, we need flatten that
      flattenOnce =
        lib.concatMapAttrs (
          key:
          val:
          if (builtins.isAttrs val && !lib.isDerivation val)
          then val
          else { ${key} = val; }
        );
      flatten = lib.fixedPoints.converge flattenOnce;

      # TODO cannot reference self
      flattenAlt = lib.concatMapAttrs (
        key:
        val:
        if (builtins.isAttrs val)
        then flattenAlt val
        else { ${key} = val; }
      );

      # flattened = flatten argLists;
      addCompilerName =
        attrset:
        attrset // lib.optionalAttrs (attrset ? stdenv) {
          compiler = lib.strings.removeSuffix "-wrapper" attrset.stdenv.cc.pname;
        };
      runs = lib.mapCartesianProduct (args: {
        inherit name script;
        args = flatten (addCompilerName args);
        drv = drv.rebuild args;
      }) argLists;
      results = lib.forEach runs (run: mkRun run);
      aggregated = aggFn results;
    in 
    aggregated;

    defaultValgrindOpts = [
      "--dump-instr=yes"
      "--collect-jumps=yes"
      "--read-inline-info=yes"
    ];
    defaultCallgrindOpts = [
      "--tool=callgrind"
      "--cache-sim=yes"
      "--branch-sim=yes"
      # "--dump-line=yes"
      "--dump-instr=yes"
      "--read-inline-info=yes"
      "--collect-jumps=yes"
      "--collect-systime=yes"
      "--collect-bus=yes"
      "--simulate-wb=yes"
      "--simulate-hwpref=yes"
      "--cacheuse=yes"
      "--callgrind-out-file=$out"
    ] ++ defaultValgrindOpts;
    mkValgrindRun =
      {
        name ? "valgrind.out",
        program,
        binaryPath ? "",
        valgrindOpts ? [],
        programArgs ? "",
        ...
      }:
      let
        debugBuild = program.overrideAttrs (old: {
          nativeBuildInputs = old.nativeBuildInputs ++ [ pkgs.keepBuildTree ];
          cmakeBuildType = "RelWithDebInfo";
          dontStrip = true;
        });
      in
      pkgs.runCommand
        name
        { inherit valgrindOpts; buildInputs = [ debugBuild pkgs.valgrind ]; }
        "valgrind $(eval echo \"$valgrindOpts\") ${debugBuild}${binaryPath} ${programArgs}"
      ; #         ^- this forces variables to be evaluated in valgrind opts as well
    csvMerge =
      inputs:
      pkgs.runCommand "merge.csv" { inherit inputs; buildInputs = [ pkgs.csvkit ]; } "csvstack $inputs > $out";
in
{
  inherit
    defaultBuildArgs
    smallBuildArgs
    mkRun
    mkParameterSweep
    
    mkValgrindRun
    defaultValgrindOpts
    defaultCallgrindOpts
    csvMerge;
}