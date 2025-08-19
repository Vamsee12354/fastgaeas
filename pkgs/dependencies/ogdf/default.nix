{
  pkgs,
  stdenv,
  optlevel ? "2",
  march ? false,
  mtune ? false,
  fastmath ? false,
  ...
}:

(pkgs.ogdf.overrideAttrs (prev: {
  version = "2023.09";
  src = pkgs.fetchFromGitHub {
    owner = prev.pname;
    repo = prev.pname;
    rev = "elderberry-202309";
    hash = "sha256-vnhPuMhz+pE4ExhRhjwHy4OilIkJ/kXc2LWU+9auY9k=";
  };
  unused_var = true;

  passthru.rebuildWith = {
    inherit stdenv;

    hardeningDisable = [ "all" ];

    env.NIX_CFLAGS_COMPILE = ''
      -O${optlevel}
      -march=${if march then "native" else "x86-64"}
      -mtune=${if mtune then "native" else "generic"}
      ${if fastmath then "-ffast-math" else ""}
    '';

    env.NIX_ENFORCE_NO_NATIVE = 0;
  };

}))
