{
  pkgs ? import <nixpkgs> { },
}:
pkgs.mkShell {
  nativeBuildInputs = [
    pkgs.cmake
  ]
  ++ (pkgs.glfw.nativeBuildInputs or [ ])
  ++ (pkgs.glew.nativeBuildInputs or [ ]);

  buildInputs = [
    pkgs.glm
    pkgs.glfw
    pkgs.glew
  ]
  ++ (pkgs.glfw.buildInputs or [ ])
  ++ (pkgs.glew.buildInputs or [ ]);

  shellHook = ''
    # project is a bit strange and wants to compile GLFW and GLEW from source...
    mkdir -p deps

    # copy the source code for GLFW and GLEW into the deps directory and make it writeable
    if [ ! -d "deps/glfw" ]; then
      cp -r ${pkgs.glfw.src} deps/glfw
      chmod -R u+w deps/glfw
    fi
    if [ ! -d "deps/glew" ]; then
      mkdir -p deps/glew
      ${pkgs.lib.getExe pkgs.gnutar} -xf ${pkgs.glew.src} -C deps/glew --strip-components=1
      make -C deps/glew -j$NIX_BUILD_CORES
    fi

    export GLM_INCLUDE_DIR="${pkgs.glm}/include"
    export GLFW_DIR="$PWD/deps/glfw"
    export GLEW_DIR="$PWD/deps/glew"

    # avoid wayland (wouldnt be an issue if we were using the system glfw and glew instead of building from source)
    unset WAYLAND_DISPLAY
  '';
}
