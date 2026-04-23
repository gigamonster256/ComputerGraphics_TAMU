{
  stdenv,
  cmake,
}:
stdenv.mkDerivation {
  name = "L-1";

  src = ./L-1;

  nativeBuildInputs = [
    cmake
  ];

  installPhase = ''
    mkdir -p $out/bin
    cp L-1 $out/bin
  '';

  meta.mainProgram = "L-1";
}
