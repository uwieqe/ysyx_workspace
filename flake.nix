{
  description = "NEMU and AM with FHS environment";

  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    # FHS 环境（有 /bin/echo）
    packages.${system}.default = pkgs.buildFHSEnv {
      name = "nemu-am";

      targetPkgs = pkgs:
        with pkgs; [
          bash
          coreutils # 提供 /bin/echo
          gcc
          gnumake

          # RISC-V 工具链
          pkgsCross.riscv32-embedded.buildPackages.gcc
          pkgsCross.riscv32-embedded.buildPackages.binutils

          # 解析工具
          bison
          flex

          # 库
          readline
          ncurses

          # 开发工具
          git
          gdb
        ];

      profile = ''
        export PS1="\[\e[1;33m\][nemu-am]\[\e[0m\] \w\$ "
        export CROSS_COMPILE=riscv32-none-elf-
        export NEMU_HOME="$PWD/nemu"
        export AM_HOME="$PWD/abstract-machine"

        echo "NEMU + AM ready"
        echo "CROSS_COMPILE=$CROSS_COMPILE"
      '';

      runScript = "bash";
    };

    # 也提供 nix develop（自动调用 nix run）
    devShells.${system}.default = pkgs.mkShell {
      shellHook = ''
        echo "Entering FHS environment..."
        exec nix run
      '';
    };
  };
}
