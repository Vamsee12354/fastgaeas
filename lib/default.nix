input @ {
  lib,
  ...
}:

{
  build    = (import ./build.nix) input;
  generate = (import ./generate.nix) input;
  run      = (import ./run.nix) input;
  plot     = (import ./plot.nix) input;

  zipArgs = attrSetOfLists:
    let 
      listLengths = lib.mapAttrsToList (_: builtins.length) attrSetOfLists;
      # compute minmal length of input lists
      minLength   = lib.fold lib.min 9223372036854775807 listLengths;
      # TODO warn if any list is too long
      tagList     = name: l: (builtins.map (e: { ${name} = e; }) l);
      # list of lists, where each element is tagged with the name of its originating attribute
      # basically the transpose of the AttrSet of Lists
      taggedLists = builtins.attrValues (builtins.mapAttrs tagList attrSetOfLists);
      # takes for each list the ith element
      zipAt       = i: lists: (builtins.map (l: builtins.elemAt l i)) lists;
      # since those should be attrsets, we can merge them together
      mergeAt     = i: lists: lib.mergeAttrsList (zipAt i lists);
      
      zipped      = builtins.genList (i: mergeAt i taggedLists) minLength;
    in
    zipped;
}