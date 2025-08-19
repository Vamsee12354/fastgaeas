{
  pkgs,
  lib,
  stdenv,
  runCommand,
  resultName ? "result.csv",
  results,
  ...
}:

runCommand resultName {
  inherit results;
  buildInputs = [ pkgs.csvkit ];
} ''
  csvstack $results > $out
''