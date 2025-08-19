# fastGraph
fastGraph is a fast graph algorithms library. Look to ``include/algorithms/dfs.h`` and ``src/target/dfs.cpp`` for a small example of how to use fastgraph.

## Building fastGraph
### Dependencies
fastGraph depends (for various things) on Boost, OGDF, igraph and LEDA. Install those first and make sure they are findable by CMake. If using nix, the build system will take care of this for you.

#### Using nix
Nix will install dependencies automatically into the nix-shell.

#### Non-nix Linux
Boost and igraph are found in the repositories of many Linux distributions. On Ubuntu, for example, run ```apt install libigraph-dev libboost-dev```. If OGDF is in the repositories of your distribution as well, install it from there, otherwise follow the build and install instructions from [their documentation](https://ogdf.netlify.app/md_doc_build#build). For LEDA, [download the source archive](https://leda.uni-trier.de/), unpack it and follow the instructions in `Install/install.txt` and `Install/unix.txt`. You should consider moving the contents of the `Incl/` directory into `/usr/include/` and the compiled binaries into `/usr/lib/`.

#### Windows
~~Install Linux.~~ Like Non-nix Linux, but you will have to build igraph as well.

TODO vcpkg


### Build using nix (should work with NixOS, nix on other Linux systems and nix on WSL systems)
This project uses the nix package manager for handling dependencies and the build process automagically. 
Tl;Dr: Enable flakes, run ```nix build <target>```.

For integration with your preferred Editor or IDE enable [direnv](https://github.com/nix-community/nix-direnv) and install any necessary Plugins. For VS Code install the [direnv extension](https://github.com/direnv/direnv-vscode). 

### Build on Linux
Use CMake. Using CMake on the command line is not a great experience, but VSCode + CMake Tools makes this mostly okay-ish.
ToDo list:
- Install build tools (for example ```sudo apt install build-essentials```)
- Install cmake (for example ```sudo apt install cmake```)
- Install VS Code
- Install the CMake Tools extension
- Try building any target

### Build on Windows
Just use CLion or WSL (or both)

## Development Environment with nix
Any dependencies managed by nix are not found by anything outside of the nix-shell (like your editor for example) without some additional setup. In the following I assume VS Code, but the instructions should work similar for other Editors and IDEs as well.

- Install [direnv](https://github.com/direnv/direnv) or [nix-direnv](https://github.com/nix-community/nix-direnv).
  - install direnv if you don't already use home-manager and don't want to install it
  - install nix-direnv if you already use home-manager or are OK with installing home-manager as well
- Install the [direnv extension](https://github.com/direnv/direnv-vscode). (VS Code specific)
- When VS Code detects the `.envrc` file in the root directory of the project, you should be prompted to allow the direnv. Otherwise `cd` into the fastGraph directory and run `direnv allow`.

If you are running nix inside a WSL container you should also [set up VS Code for working with the WSL](https://code.visualstudio.com/docs/remote/wsl).
