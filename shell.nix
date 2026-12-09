{  pkgs ? import <nixpkgs> { } }:
pkgs.mkShell {
  # Packages
  buildInputs = with pkgs; [
    # C/C++
    clang
    lldb

    # Config
    pkg-config
    
    # SDL
    sdl3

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
