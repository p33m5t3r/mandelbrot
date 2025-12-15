{
  description = "wayland+sokol C graphics development flake";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        buildInputs = with pkgs; [
          # c compiler/tools
          wget
          clang
          clang-tools

          # openGL
          libGL

          # XWayland compatibility layer
          xorg.libX11
          xorg.libXcursor
          xorg.libXi
        ];
      };
    };
}
