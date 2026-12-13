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
    mesa-demos

    # Build
    meson
    ninja
    cmake
  ];

  # Commands
  shellHook = ''
    export CC=clang
    export CXX=clang++

    # Allows VSCode Server to use GUI
    if [ "$(id -un)" = "openvscode-server" ]; then
      export LIBGL_DRIVERS_PATH="${pkgs.mesa}/lib/dri"
      export __EGL_VENDOR_LIBRARY_FILENAMES="${pkgs.mesa}/share/glvnd/egl_vendor.d/50_mesa.json"
      export LD_LIBRARY_PATH="${pkgs.lib.makeLibraryPath [ pkgs.libglvnd pkgs.mesa ]}''${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
      export LIBGL_ALWAYS_SOFTWARE="1"
      export GALLIUM_DRIVER="llvmpipe"
    fi

    echo "🔧 ===- Terminal Development Environment -=== 🔧"
    echo " • Clang Compiler"
    echo " • Meson Builder"
    echo " • CMake Builder"
  '';
}
