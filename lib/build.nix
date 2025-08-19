{
  lib,
  ...
}:

let
  _rebuild =
    drv:
    rebuildArgs:
    let
      overriddenDrv = drv.override rebuildArgs;
    in
    mkRebuildable (overriddenDrv.overrideAttrs (prevs:
      (prevs.passthru.rebuildWith or { })
      // { buildInputs = lib.forEach (prevs.buildInputs or [ ]) (drv: if drv ? rebuild then drv.rebuild rebuildArgs else drv); }
    ));
  mkRebuildable =
    drv:
    drv // { rebuild = _rebuild drv; rebuildFuncArgs = drv; }
    ;
in

{
  inherit
    mkRebuildable
    ;
}
