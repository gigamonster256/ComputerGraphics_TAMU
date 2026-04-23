{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";

  outputs =
    { self, ... }@inputs:
    let
      inherit (inputs.nixpkgs) lib;

      systems = [
        "x86_64-linux"
      ];

      forEachSystem =
        f:
        lib.genAttrs systems (
          system:
          f (
            import inputs.nixpkgs {
              inherit system;
            }
          )
        );
    in
    {
      devShells = forEachSystem (pkgs: {
        default = import ./shell.nix { inherit pkgs; };
      });

      packages = forEachSystem (pkgs: {
        L-1 = pkgs.callPackage ./L-1.nix { };
        L00 = pkgs.callPackage ./L00.nix { };
        L01 = pkgs.callPackage ./L01.nix { };
      });

      formatter = forEachSystem (pkgs: pkgs.nixfmt-tree);
    };
}
