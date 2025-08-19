{
  pkgs,
  result,
  ...
}:
let
  utils = pkgs.callPackage ../utils/plot_utils.nix { };

  plotScript = utils.mkPlotScript {
    src = ../../scripts/process_sweep.py;
    deps = with pkgs.python3Packages; [
      numpy
      pandas
      matplotlib
    ];
  };
in

utils.mkPlot "dfs_result" result plotScript
