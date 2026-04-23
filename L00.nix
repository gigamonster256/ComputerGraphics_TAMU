{
  lib,
  stdenv,
  cmake,
  glm,
  glfw,
  glew,
  gnutar,
  makeWrapper,
}:
stdenv.mkDerivation {
  name = "L00";

  src = ./L00;

  nativeBuildInputs = [
    cmake
    makeWrapper
  ]
  ++ (glfw.nativeBuildInputs or [ ])
  ++ (glew.nativeBuildInputs or [ ]);

  buildInputs = [
    glm
    glfw
    glew
  ]
  ++ (glfw.buildInputs or [ ])
  ++ (glew.buildInputs or [ ]);

  preConfigure = ''
    mkdir -p deps

    if [ ! -d "deps/glfw" ]; then
      cp -r ${glfw.src} deps/glfw
      chmod -R u+w deps/glfw
    fi
    if [ ! -d "deps/glew" ]; then
      mkdir -p deps/glew
      ${lib.getExe gnutar} -xf ${glew.src} -C deps/glew --strip-components=1
      make -C deps/glew -j$NIX_BUILD_CORES
    fi

    export GLM_INCLUDE_DIR="${glm}/include"
    export GLFW_DIR="$PWD/deps/glfw"
    export GLEW_DIR="$PWD/deps/glew"
  '';

  installPhase = ''
    mkdir -p $out/bin
    cp L00 $out/bin/L00
    wrapProgram $out/bin/L00 --unset WAYLAND_DISPLAY
  '';

  meta.mainProgram = "L00";
}
