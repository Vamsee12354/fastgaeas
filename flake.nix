{
  description = "fastGraph library";
  inputs = {
    # we should pin nixpkgs to a stable version at 25.05 release
    nixpkgs.url = "github:nixos/nixpkgs/nixos-25.05";
    nixpkgs-unstable.url = "github:nixos/nixpkgs/nixpkgs-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };
  outputs = {
    self,
    nixpkgs,
nixpkgs-unstable,
    flake-utils,
    ...
  }:
  flake-utils.lib.eachDefaultSystem (
    system:
    let
      pkgs     = import nixpkgs { inherit system; };
      lib      = pkgs.lib;
      clangEnv = pkgs.llvmPackages_20.stdenv;
      gccEnv   = pkgs.gcc14Stdenv;

      nixutils = import ./lib { inherit pkgs lib clangEnv gccEnv; };
      rebuildableCallPackage = pkg: attrs: nixutils.build.mkRebuildable (pkgs.callPackage pkg attrs); 

      leda   = rebuildableCallPackage ./pkgs/dependencies/leda   { };
      ogdf   = rebuildableCallPackage ./pkgs/dependencies/ogdf   { };
      igraph = rebuildableCallPackage ./pkgs/dependencies/igraph { };
      lemon  = rebuildableCallPackage ./pkgs/dependencies/lemon  { };
      boost  = pkgs.boost; # header-only, nothing to rebuild

      mkPackages = name: {
        ${name} = rebuildableCallPackage ./pkgs/${name} {
          inherit leda ogdf igraph lemon;
        };
        "${name}_sweep" = pkgs.callPackage ./pkgs/${name}/sweep.nix {
          inherit nixutils;
          sweepDrv = self.packages.${system}.${name};
        };
        # "${name}_plot" = pkgs.callPackage ./pkgs/${name}/plot.nix {
        #   result = self.packages.${system}."${name}_sweep";
        # };
      };
    in
    {
      packages = {
        inherit leda ogdf igraph lemon;
        # TODO ADD YOUR PACKAGE DEFINITIONS BELOW HERE
        scc_valgrind = nixutils.run.mkValgrindRun {
          program = self.packages.${system}.scc;
          programArgs = "10 20 32";
          valgrindOpts = nixutils.run.defaultCallgrindOpts;
          binaryPath = "/bin/fastgraph_scc";
        };
      } // (lib.attrsets.mergeAttrsList [
        (mkPackages "dfs")
        (mkPackages "scc")
      ]);

      devShells = {
        default = import ./shell.nix {
          inherit pkgs;
          stdenv.package = clangEnv;
          extraPackages = [
            # rebuild with clang because gcc emits incompatible symbols
            (leda.rebuild { stdenv = clangEnv; })
            ogdf
          ];
        };
        
        profiler = pkgs.mkShell {
          OBJDUMP_FORMAT="objdump -Mintel -C -d --start-address=0x%1 --stop-address=0x%2 %3";
          packages = with pkgs; [
            hotspot
            valgrind
            kdePackages.kcachegrind
          ];
        };
      };

      formatter = pkgs.nixfmt-rfc-style;
    }
  );

}
