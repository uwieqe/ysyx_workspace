all:
	@echo "Write this Makefile by your self."

sim:
	verilator --cc --exe --trace-fst --build -j 0 -Wall ./vsim/sim_main.cpp ./vsrc/top.v --top-module top --Mdir obj_dir
	$(call git_commit, "sim RTL") # DO NOT REMOVE THIS LINE!!!
	@echo "Write this Makefile by your self."

include ../Makefile
