{
  pkgs ? import <nixpkgs> { },
  stdenv ? { },
  extraPackages ? [ ],
  ...
}:

(if stdenv ? package then pkgs.mkShell.override { stdenv = stdenv.package; } else pkgs.mkShell) {
  NIX_ENFORCE_NO_NATIVE = 0;
  NIX_HARDENING_ENABLE  = 0;
  # NIX_DEBUG             = 1;
  hardeningDisable      = [ "all" ];
  packages = extraPackages
  ++ (with pkgs; [
    # add gcc as well, since only clang is given by the stdenv
    gcc14

    # builder
    cmake
    ninja
    
    # rust
    cargo
    rustc
    
    # debugger
    gdb
    llvmPackages.lldb
    rr
    
    # other tools
    clang-tools
    clang-analyzer
    doxygen
    bc
    resolve-march-native
    
    # fastgraph dependencies
    igraph
    boost
    lemon-graph
    python3
    python3Packages.igraph
    python3Packages.networkx
    python3Packages.numpy
    python3Packages.pandas
    python3Packages.matplotlib

    # some nix stuff
    nixfmt-rfc-style
    nil
    nixd
  ]);
}
