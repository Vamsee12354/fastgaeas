{
  pkgs,
  stdenv,
  optlevel ? "2",
  march ? false,
  mtune ? false,
  fastmath ? false,
  ...
}:

pkgs.lemon-graph.overrideAttrs {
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
}
