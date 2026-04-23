{
  stdenv,
  cmake,
}:
stdenv.mkDerivation {
  name = "L01";

  src = ./L01;

  nativeBuildInputs = [
    cmake
  ];

  installPhase = ''
    mkdir -p $out/bin
    cp L01 $out/bin
  '';

  meta.mainProgram = "L01";
}