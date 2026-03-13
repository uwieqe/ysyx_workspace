BUILD_DIR = ./build

PRJ = playground
MOD = RV32IM
MILL = ./mill

CAPSTONE_DIR := $(abspath ./tools/capstone/repo)
LIBCAPSTONE := $(CAPSTONE_DIR)/libcapstone.so.5

CFLAGS  += -I$(CAPSTONE_DIR)/include
LDLIBS  += -L$(CAPSTONE_DIR) -lcapstone -Wl,-rpath,$(CAPSTONE_DIR)
playground/csrc/RV32IM/utils/disasm.c: $(LIBCAPSTONE)
$(LIBCAPSTONE):
	$(MAKE) -C tools/capstone

VERILATOR = verilator
VERILATOR_CFLAGS += -MMD --build -cc  \
				-O3 --x-assign fast --x-initial fast --noassert \
				-CFLAGS "$(CFLAGS)"
VERILATOR_GDB_FLAGS = -MMD --build -cc  \
				-O3 --x-assign fast --x-initial fast --noassert \
				-CFLAGS "$(CFLAGS) -g -ggdb3 -O3 -DDEBUG"
LDLIBS += -lreadline -ldl 
				

TOPNAME ?= cpuTop
INC_DIR = $(abspath ./$(PRJ)/csrc/$(MOD)/include)
INCLUDES = $(addprefix -I, $(INC_DIR)) 
CFLAGS += $(INCLUDES)
OBJ_DIR = $(BUILD_DIR)/obj_dir

BIN = $(BUILD_DIR)/$(TOPNAME)
BIN_GDB = $(BUILD_DIR)/$(TOPNAME)_gdb
NPC_ARGS = -t -d $(abspath $(NEMU_HOME)/build/riscv32-nemu-interpreter-so)

# project source
VSRCS = $(shell find $(abspath $(BUILD_DIR)) -name "*.v" -or -name "*.sv")
CSRCS = $(shell find $(abspath ./$(PRJ)/csrc/$(MOD)) -name "*.c" -or -name "*.cc" -or -name "*.cpp")

test:
	./mill -i $(PRJ).test

verilog:
	$(call git_commit, "generate verilog")
	mkdir -p $(BUILD_DIR)
	./mill -i $(PRJ).runMain $(MOD).Elaborate --split-verilog --target-dir $(BUILD_DIR)

help:
	./mill -i $(PRJ).runMain $(MOD).Elaborate --help

reformat:
	./mill -i __.reformat

checkformat:
	./mill -i __.checkFormat

bsp:
	./mill -i mill.bsp.BSP/install

idea:
	./mill -i mill.idea.GenIdea/idea

clean:
	-rm -rf $(BUILD_DIR)

.PHONY: test verilog help reformat checkformat clean

# 确保 capstone 先构建（作为顺序依赖，不进入 $^）
sim sim-gdb: | $(LIBCAPSTONE)

sim: $(VSRCS) $(CSRCS)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@rm -rf $(OBJ_DIR)
	$(VERILATOR) $(VERILATOR_CFLAGS) \
		--top-module $(TOPNAME) $(VSRCS) $(CSRCS) \
		--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN)) \
		--trace-fst -LDFLAGS "$(LDLIBS)"

run: sim
	@mkdir -p $(BUILD_DIR)
	@$(abspath $(BIN)) $(NPC_ARGS)

gdb: sim-gdb
	@mkdir -p $(BUILD_DIR)
	@gdb -ex "set auto-load safe-path $(abspath $(BUILD_DIR))" --args $(abspath $(BIN_GDB)) $(NPC_ARGS)

sim-gdb: $(VSRCS) $(CSRCS)
	@rm -rf $(OBJ_DIR)
	$(VERILATOR) \
		$(VERILATOR_GDB_FLAGS) \
		--top-module $(TOPNAME) $(VSRCS) $(CSRCS) \
		--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN_GDB)) \
		--trace-fst -LDFLAGS "$(LDLIBS)"

-include ../Makefile
