{
  pkgs,
  lib,
  stdenv,
  runCommand,
  programDerivation,
  runtimeArgSets ? { },
  runs ? 1,
  resultName ? "result.csv",
  extraPrograms ? [ ],
  bashCommand,
  ...
}:

let
  runtimeArgCombination = lib.cartesianProduct (
    runtimeArgSets // { runs = (lib.lists.range 1 runs); }
  );

  sweep =
    runtimeArgs:
    lib.forEach runtimeArgs (
      runtimeArgs:
      runCommand resultName (
        {
          buildInputs = [ programDerivation ] ++ extraPrograms;
        }
        // runtimeArgs
      ) bashCommand
    );
in

sweep runtimeArgCombination
