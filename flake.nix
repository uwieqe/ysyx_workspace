{
  description = "NPC NEMU AM with FHS environment";

  inputs.nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";

  outputs = {
    self,
    nixpkgs,
  }: let
    system = "x86_64-linux";
    pkgs = nixpkgs.legacyPackages.${system};
  in {
    packages.${system}.default = pkgs.buildFHSEnv {
      name = "nemu-am";

      targetPkgs = pkgs:
        with pkgs; [
          # 基础工具
          bash
          bear
          coreutils
          findutils
          gnugrep
          gnused
          which
          curl
          openssh

          # C/C++ 工具链
          gcc
          glibc
          glibc.dev
          linuxHeaders
          gnumake

          # RISC-V 工具链
          pkgsCross.riscv32-embedded.buildPackages.gcc
          pkgsCross.riscv32-embedded.buildPackages.binutils

          # Java（Mill wrapper 需要）
          jdk17

          # Scala 依赖管理
          coursier

          # Verilog 工具
          verilator
          gtkwave
          circt

          # SDL2 库
          SDL2
          SDL2.dev

          # 解析工具
          bison
          flex

          # 开发库
          readline
          readline.dev
          ncurses
          zlib
          zlib.dev
          ffmpeg

          # 模拟器相关
          dtc

          # 开发工具
          git
          gdb
        ];

      profile = ''
        if [ -n "''${YSYX_PROFILE_LOADED-}" ]; then
          return
        fi
        export YSYX_PROFILE_LOADED=1

        # 修复 SSH 符号链接权限问题
        if [ -L "$HOME/.ssh/config" ]; then
          # 如果 config 是符号链接，复制真实内容
          SSH_CONFIG_TEMP=$(mktemp)
          cat "$HOME/.ssh/config" > "$SSH_CONFIG_TEMP"
          rm "$HOME/.ssh/config"
          mv "$SSH_CONFIG_TEMP" "$HOME/.ssh/config"
          chmod 600 "$HOME/.ssh/config"
        fi

        # 确保其他 SSH 文件权限正确
        chmod 700 "$HOME/.ssh" 2>/dev/null || true
        chmod 600 "$HOME/.ssh"/id_* 2>/dev/null || true
        chmod 644 "$HOME/.ssh/known_hosts" 2>/dev/null || true

        export PS1="\[\e[1;33m\][ysyx-dev]\[\e[0m\] \w\$ "

        # RISC-V 工具链
        export CROSS_COMPILE=riscv32-none-elf-

        # 环境变量
        export NEMU_HOME="$PWD/nemu"
        export AM_HOME="$PWD/abstract-machine"
        export NPC_HOME="$PWD/npc"

        # Java
        export JAVA_HOME="${pkgs.jdk17}"
        export PATH="$JAVA_HOME/bin:$PATH"

        # Chisel/CIRCT
        export CHISEL_FIRTOOL_PATH="${pkgs.circt}/bin"

        # Mill 缓存
        export MILL_DOWNLOAD_PATH="$HOME/.cache/mill/download"
        mkdir -p "$MILL_DOWNLOAD_PATH"

        # Coursier 缓存
        export COURSIER_CACHE="$HOME/.cache/coursier"
        mkdir -p "$COURSIER_CACHE"

        # Ivy2 缓存
        export IVY2_CACHE_DIR="$HOME/.ivy2/cache"
        mkdir -p "$IVY2_CACHE_DIR"

        echo "=========================================="
        echo "YSYX 开发环境已加载"
        echo ""
        echo "工具版本："
        echo "  GCC:       $(gcc --version | head -n1)"
        echo "  RISC-V:    $(riscv32-none-elf-gcc --version 2>/dev/null | head -n1 || echo 'Not found')"
        echo "  SSH:       $(ssh -V 2>&1 | head -n1)"
        echo "  Java:      $(java -version 2>&1 | head -n1)"
        echo "  Verilator: $(verilator --version | head -n1)"
        echo ""
        echo "Mill 配置："
        echo "  使用项目的 ./mill wrapper"
        echo "  版本由 .mill-version 控制"
        echo "  缓存目录: $MILL_DOWNLOAD_PATH"
        echo ""
        echo "首次运行 ./mill 会自动下载（约 70MB）"
        echo "后续运行将使用缓存"
        echo "=========================================="
      '';

      runScript = "bash";
    };
  };
}
