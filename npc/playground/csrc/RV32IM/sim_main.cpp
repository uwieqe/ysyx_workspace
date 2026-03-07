#include "VcpuTop.h"
#include "VcpuTop___024root.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include "pmem.h"
#include "core.h"
#include <stdio.h>

bool is_ebreak = false;

extern NpcCore* global_core;

extern "C" void handle_ebreak() {
  global_core->show_info();
  printf("EBREAK encountered. Simulation halted.\n");
  is_ebreak = true;
}

int main(int argc, char **argv) {
  global_core = new NpcCore;
  global_core->init(argc, argv);
  Log("init finish.");
  global_core->engine_start();
  Log("execute finish");
  int ret = global_core->is_exit_status_bad();
  return ret;
}
