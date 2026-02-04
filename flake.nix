{
  description = "NEMU and AM with custom CROSS_COMPILE";

  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
    in {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [
          gcc
          gnumake
          
          # RISC-V 工具链
          pkgsCross.riscv64.buildPackages.gcc
          pkgsCross.riscv64.buildPackages.binutils
          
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
        
        shellHook = ''
          export PS1="\[\e[1;33m\][nemu-am]\[\e[0m\] \w\$ "
          
          # ===== 关键配置 =====
          export CROSS_COMPILE=riscv64-unknown-elf-
          # ====================
          
          export NEMU_HOME="$PWD/nemu"
          export AM_HOME="$PWD/abstract-machine"
          
          echo "╔══════════════════════════════════════╗"
          echo "║  NEMU + AM Environment               ║"
          echo "╠══════════════════════════════════════╣"
          echo "║  CROSS_COMPILE = $CROSS_COMPILE"
          echo "║  Toolchain: $(${CROSS_COMPILE}gcc --version 2>/dev/null | head -1 | awk '{print $3}')"
          echo "╚══════════════════════════════════════╝"
        '';
      };
    };
}
