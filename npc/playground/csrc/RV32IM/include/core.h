#ifndef CORE_H
#define CORE_H
#include "VcpuTop.h"
#include "VcpuTop___024root.h"
#include "verilated.h"
#include "sdb.h"
#include "utils.h"
#include <cstdint>

inline uint32_t get_pc(VcpuTop *top) { return top->io_pc; }

inline uint32_t get_inst(VcpuTop *top) { return top->io_instr; }

inline uint32_t get_gpr(VcpuTop *top, int n) {
  if (n == 0)
    return 0;
  auto root = top->rootp;
  switch (n) {
  case 1:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_1;
  case 2:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_2;
  case 3:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_3;
  case 4:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_4;
  case 5:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_5;
  case 6:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_6;
  case 7:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_7;
  case 8:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_8;
  case 9:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_9;
  case 10:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_10;
  case 11:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_11;
  case 12:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_12;
  case 13:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_13;
  case 14:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_14;
  case 15:
    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_15;
  case 16:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_16;
    //  case 17:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_17;
    //  case 18:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_18;
    //  case 19:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_19;
    //  case 20:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_20;
    //  case 21:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_21;
    //  case 22:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_22;
    //  case 23:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_23;
    //  case 24:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_24;
    //  case 25:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_25;
    //  case 26:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_26;
    //  case 27:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_27;
    //  case 28:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_28;
    //  case 29:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_29;
    //  case 30:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_30;
    //  case 31:
    //    return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_31;
  default:
    return 0;
  }
}

class NpcCore {
public:
  NpcCore();
  ~NpcCore();
  void init(int argc, char **argv);
  void engine_start();
  void npc_ebreak_handle();
  int is_exit_status_bad();
  void show_info();
  void cpu_exec(uint64_t n);
  void set_npc_state(int state, vaddr_t pc = 0, uint32_t ret = 0);
  VcpuTop *top;

private:
  void parser_args(int argc, char **argv);
  void welcome();
  void sdb_main_loop();
  void single_cycle();
  void reset(int n);
  VerilatedContext *contextp;
  VerilatedFstC *tfp;
  char *image_file = nullptr;
  char *wave_file = nullptr;
  char *log_file = nullptr;
  char *ref_so = nullptr;
  uint8_t *pmem;
  bool batch_mode = false;
  bool diff_en = false;
  bool trace_en = false;
  NPCState npc_state = {NPC_STOP, 0, 0};
};

extern NpcCore *global_core;

#endif
