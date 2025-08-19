{
  pkgs,
  lib,
  stdenv,
  runCommand,
  result,
  scriptPath,
  scriptDependencies ? [ pkgs.python3Packages.numpy pkgs.python3Packages.pandas pkgs.python3Packages.matplotlib ]
  ...
}:
let
  plotScript = stdenv.mkDerivation {
    name = "dfs_sweep_plots";
    src = scriptPath;
    dontBuild = true;
    propagatedBuildInputs = scriptDependencies;
    installPhase = ''
      cp $src $out
    '';
  };
  resultList = if lib.isList result then result else [ result ];
in

lib.forEach resultList result: (
  runCommand "results" {
    nativeBuildInputs = [ pkgs.python3 plotScript ];
  } ''
    mkdir $out
    ${pkgs.python3}/bin/python3 ${plotScript} ${result} $out 
  ''
)