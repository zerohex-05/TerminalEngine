{  pkgs ? import <nixpkgs> { } }:
pkgs.mkShell {
  # Packages
  buildInputs = with pkgs; [
    # C/C++
    clang-tools
    clang
    lldb

    # Config
    pkg-config
    
    # AV
    sdl3
    mesa
    mesa_glu

    # Build
    meson
    ninja
  ];

  # Commands
  shellHook = ''
    export CC=clang
    export CXX=clang++

    echo "🔧 ===- Terminal Development Environment -=== 🔧"
    echo " • Clang Compiler"
    echo " • Meson Builder"
  '';
}
