{
	description = "rpl compiler";

	inputs = {
		nixpkgs.url = "github:nixos/nixpkgs/nixpkgs-unstable";

		arena.url = "github:attic-v/arena";
		arena.inputs.nixpkgs.follows = "nixpkgs";

		box.url = "github:attic-v/box";
		box.inputs.nixpkgs.follows = "nixpkgs";
	};

	outputs = { self, nixpkgs, arena, box }:
	let
		system = "x86_64-linux";
		pkgs = import nixpkgs { inherit system; };
	in
	{
		packages.${system}.default = pkgs.stdenv.mkDerivation {
			name = "rpl";
			src = self;

			nativeBuildInputs = [
				pkgs.meson
				pkgs.ninja
				pkgs.pkg-config
			];

			buildInputs = [
				arena.packages.${system}.default
				box.packages.${system}.default
				pkgs.pkg-config
			];
		};
	};
}
