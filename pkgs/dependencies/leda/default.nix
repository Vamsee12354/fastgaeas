{
  pkgs,
  lib,
  stdenv,
  optlevel ? "2",
  march ? false,
  mtune ? false,
  fastmath ? false,
  ...
}:

let
  version = "7.2";
  pname = "LEDA";
in
stdenv.mkDerivation {
  inherit pname version;

  src = pkgs.fetchzip {
    url = "https://leda.uni-trier.de/leda/download/${pname}-${version}.tgz";
    sha256 = "sha256-/ZxcnSFC+pyzx9+r2VB+OSNc/US6FEIYkiLRpmJ+20k=";
  };

  nativeBuildInputs = with pkgs; [ yasm ];
  buildInputs = with pkgs; [ xorg.libX11 xorg.libXft ];
  propagatedBuildInputs = with pkgs; [xorg.libX11 xorg.libXft ];

  outputs = [ "out" "dev" ];

  dontConfigure = true;

  patches = [ ./terminal.patch ./_base_panel.patch ];


  preBuild = ''
    ./lconfig "$CXX" shared
    touch .license
    buildFlagsArray+=(lib -j`nproc --ignore=1`)
  '';

  installPhase = ''
    mkdir -p $out/lib $dev/include $dev/lib/pkgconfig

    cp -L libleda.so $out/lib
    cp -L -r incl/. $dev/include/

    cat <<EOF > $dev/lib/pkgconfig/LEDA.pc
    prefix=$out
    exec_prefix=$out
    libdir=$out/lib
    includedir=$dev/include

    Name: LEDA
    Version: ${version}
    Description: The LEDA library
    Libs: -L''${libdir} -lleda
    Cflags: -I''${includedir}
    EOF
  '';

  # workaround for buggy leda code
  env.NIX_CFLAGS_COMPILE = ''
    ${
      if lib.hasInfix "gcc" stdenv.cc.name
      then "-Wno-error=cast-user-defined"
      else "-Wno-error=tautological-constant-out-of-range-compare"
    }
  '';

  passthru.rebuildWith = {
    inherit stdenv;

    hardeningDisable = [ "all" ];
    
    # LEDA does not handle -Os very well for whatever reason.
    # newer gcc version cannot compile LEDA if -Wcast-user-defined is
    # enabled, so we need to explicetly disable it
    # same for -Wtautological-constant-out-of-range-compare on clang
    env.NIX_CFLAGS_COMPILE = ''
      -O${if optlevel == "s" then "2" else optlevel}
      -march=${if march then "native" else "x86-64"}
      -mtune=${if mtune then "native" else "generic"}
      ${if fastmath then "-ffast-math" else ""}
      ${
        if lib.hasInfix "gcc" stdenv.cc.name
        then "-Wno-error=cast-user-defined"
        else "-Wno-error=tautological-constant-out-of-range-compare"
      }
    '';
    env.NIX_ENFORCE_NO_NATIVE = 0;
  };
}
