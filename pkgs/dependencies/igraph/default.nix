{
  pkgs,
  stdenv,
  optlevel ? "2",
  march ? false,
  mtune ? false,
  ...
}:
let 
  version = "0.10.15";
in
pkgs.igraph.overrideAttrs (prev: {
  inherit version;
  src = pkgs.fetchFromGitHub {
    owner = prev.pname;
    repo = prev.pname;
    rev = version;
    hash = "sha256-c5yZI5AfaO/NFyy88efu1COb+T2r1LpHhUTfilw2H1U=";
  };

  doCheck = false;

  passthru.rebuildWith = {
    # this will change stdenv to whatever is given with the input
    inherit stdenv;

    hardeningDisable = [ "all" ];
    
    # igraph does not handle -ffast-math very well, do not use!
    env.NIX_CFLAGS_COMPILE = ''
      -O${optlevel}
      -march=${if march then "native" else "x86-64"}
      -mtune=${if mtune then "native" else "generic"}
    '';

    env.NIX_ENFORCE_NO_NATIVE = 0;
  };
})
