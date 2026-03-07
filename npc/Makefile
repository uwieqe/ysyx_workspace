BUILD_DIR = ./build

PRJ = playground
MOD = RV32IM
MILL = ./mill

VERILATOR = verilator
VERILATOR_CFLAGS += -MMD --build -cc  \
				-O3 --x-assign fast --x-initial fast --noassert \
				-CFLAGS "$(CFLAGS)"
VERILATOR_GDB_FLAGS = -MMD --build -cc  \
				-O3 --x-assign fast --x-initial fast --noassert \
				-CFLAGS "$(CFLAGS) -g -ggdb3 -O3 -DDEBUG"
LDLIBS = -lreadline 
				

TOPNAME ?= cpuTop
INC_DIR = $(abspath ./$(PRJ)/csrc/$(MOD)/include)
INCLUDES = $(addprefix -I, $(INC_DIR)) 
CFLAGS += $(INCLUDES)
OBJ_DIR = $(BUILD_DIR)/obj_dir

BIN = $(BUILD_DIR)/$(TOPNAME)
BIN_GDB = $(BUILD_DIR)/$(TOPNAME)_gdb
NPC_ARGS ?=  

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

sim: $(VSRCS) $(CSRCS)
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@rm -rf $(OBJ_DIR)
	$(VERILATOR) $(VERILATOR_CFLAGS) \
		--top-module $(TOPNAME) $^ \
		--Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN))\
		--trace-fst -LDFLAGS "$(LDLIBS)"

run: sim
	@mkdir -p $(BUILD_DIR)
	@$(abspath $(BIN)) $(NPC_ARGS)

gdb: sim-gdb
	@mkdir -p $(BUILD_DIR)
	@gdb -ex "set auto-load safe-path $(abspath $(BUILD_DIR))" --args $(abspath $(BIN_GDB)) $(NPC_ARGS)

sim-gdb: $(VSRCS) $(CSRCS)
	@rm -rf $(OBJ_DIR)
	$(VERILATOR)  \
		$(VERILATOR_GDB_FLAGS) \
        --top-module $(TOPNAME) $^ \
        --Mdir $(OBJ_DIR) --exe -o $(abspath $(BIN_GDB))\
        --trace-fst -LDFLAGS "$(LDLIBS)"

-include ../Makefile
