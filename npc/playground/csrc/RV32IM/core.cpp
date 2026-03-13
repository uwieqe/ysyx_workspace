#include "core.h"
#include "debug.h"
#include "sdb.h"
#include "verilated.h"
#include "verilated_fst_c.h"
#include "VcpuTop.h"
#include "VcpuTop___024root.h"
#include "pmem.h"
#include "utils.h"
#include <cstddef>
#include <cstdint>
#include <getopt.h>

extern bool is_ebreak;
uint64_t g_nr_guest_inst = 1;
static uint64_t g_timer = 0; // unit: us
static void statistic() {
  IFNDEF(CONFIG_TARGET_AM, setlocale(LC_NUMERIC, ""));
#define NUMBERIC_FMT MUXDEF(CONFIG_TARGET_AM, "%", "%'") PRIu64
  Log("host time spent = " NUMBERIC_FMT " us", g_timer);
  Log("total guest instructions = " NUMBERIC_FMT, g_nr_guest_inst);
  if (g_timer > 0)
    Log("simulation frequency = " NUMBERIC_FMT " inst/s",
        g_nr_guest_inst * 1000000 / g_timer);
  else
    Log("Finish running in less than 1 us and can not calculate the simulation "
        "frequency");
}

void assert_fail_msg() {
  reg_display();
  statistic();
}
NpcCore *global_core;

NpcCore::NpcCore() {}

NpcCore::~NpcCore() {
  if (tfp) {
    tfp->close();
    delete tfp;
    tfp = nullptr;
  }
  if (top) {
    top->final();
    delete top;
    top = nullptr;
  }
  if (contextp) {
    delete contextp;
    contextp = nullptr;
  }
}

void NpcCore::init(int argc, char **argv) {
  parser_args(argc, argv);
  contextp = new VerilatedContext;
  contextp->commandArgs(argc, argv);
  top = new VcpuTop{contextp};
  // === 波形追踪设置 ===
  Verilated::traceEverOn(true); // 启用追踪
  tfp = new VerilatedFstC;      // 创建追踪对象
  top->trace(tfp, 99);          // 追踪99层深度
  if (wave_file) {
    tfp->open(wave_file); // 打开波形文件
    Log("Waveform will be recorded to %s", wave_file);
  } else {
    tfp->open("waveform.fst");
    Log("Waveform will be recorded to waveform.fst");
  }
  if (image_file) {
    image_load(image_file);
    Log("Image loaded from %s", image_file);
  } else {
    image_load_default();
    Log("Using default image.");
  }
  pmem = guest_to_host(PMEM_BASE);
  void init_log(const char *log_file);
  if (log_file) {
    init_log(log_file);
  } else {
    init_log("log.txt");
  }
  if (diff_en) {
    Assert(ref_so, "no ref");
    void init_difftest(char *ref_so_file, long img_size, int port);
    init_difftest(ref_so, sizeof(pmem), 1234);
  }
  welcome();
}

void NpcCore::show_info() {
  printf("Time: %lu ps | NPC State: %d | PC: " FMT_WORD " | INSTR: " FMT_WORD
         " | ",
         contextp->time(), npc_state.state, top->io_pc, top->io_instr);
}

void NpcCore::engine_start() {
  reset(1);
  is_ebreak = false;
  printf("Reset finished. Start executing instructions.\n");
  if (batch_mode) {
    cpu_exec(-1ull);
  } else {
    // TODO();
    sdb_main_loop();
  }
}

void sdb_mainloop();
void NpcCore::sdb_main_loop() {
  init_wp_pool();
  void init_regex();
  init_regex();
  void init_disasm();
  init_disasm();
  sdb_mainloop();
}

void NpcCore::cpu_exec(uint64_t n) {
  switch (npc_state.state) {
  case NPC_END:
  case NPC_ABORT:
  case NPC_QUIT:
    printf("Program execution has ended. To restart the program, exit NPC and "
           "run again.\n");
    return;
  default:
    npc_state.state = NPC_RUNNING;
  }

  uint64_t timer_start = get_time();
  char logbuf[128];
  char *p;

  for (uint64_t i = 0; i < n; i++) {
    g_nr_guest_inst++;
    // itrace
    if (trace_en) {
      p = logbuf;
      p += snprintf(p, sizeof(logbuf), FMT_WORD ":", top->io_pc);
      int ilen = 4; // no suport other lenth yet
      uint8_t *inst = (uint8_t *)&top->io_instr;
      for (int i = ilen - 1; i >= 0; i--) {
        p += snprintf(p, 4, " %02x", inst[i]);
      }
      p += snprintf(p, 4, "  ");

      void disassemble(char *str, int size, uint64_t pc, uint8_t *code,
                       int nbyte);
      disassemble(p, logbuf + sizeof(logbuf) - p, top->io_pc,
                  (uint8_t *)&top->io_instr, ilen);

      log_write("%s\n", logbuf);
    }
    if (diff_en) {
      void difftest_step(vaddr_t pc, vaddr_t npc);
      difftest_step(top->io_pc, top->io_pc + 4);
    }
    single_cycle();
    if (is_ebreak) {
      set_npc_state(NPC_END, top->io_pc, get_gpr(top, 10));
      break;
    }
  }

  uint64_t timer_end = get_time();
  g_timer += timer_end - timer_start;

  switch (npc_state.state) {
  case NPC_RUNNING:
  case NPC_STOP:
    break;
  case NPC_END:
  case NPC_ABORT:
    Log("npc: %s at pc = " FMT_WORD,
        (npc_state.state == NPC_ABORT
             ? ANSI_FMT("ABORT", ANSI_FG_RED)
             : (npc_state.halt_ret == 0
                    ? ANSI_FMT("HIT GOOD TRAP", ANSI_FG_GREEN)
                    : ANSI_FMT("HIT BAD TRAP", ANSI_FG_RED))),
        npc_state.halt_pc);
    // fall through
  case NPC_QUIT:
    statistic();
  default:
    break;
  }
}

void NpcCore::set_npc_state(int state, vaddr_t pc, uint32_t ret) {
  npc_state.state = state;
  npc_state.halt_pc = pc;
  npc_state.halt_ret = ret;
}

int NpcCore::is_exit_status_bad() {
  int good = (npc_state.state == NPC_QUIT ||
              (npc_state.state == NPC_END && npc_state.halt_ret == 0));
  return !good;
}

void NpcCore::single_cycle() {
  top->clock = 0;
  top->eval();
  tfp->dump(contextp->time()); // 记录当前时间点的信号状
  contextp->timeInc(1);
  top->clock = 1;
  top->eval();
  tfp->dump(contextp->time()); // 记录当前时间点的信号状
  contextp->timeInc(1);
}
void NpcCore::reset(int n) {
  top->reset = 1;
  while (n-- > 0)
    single_cycle();
  top->reset = 0;
}

void NpcCore::parser_args(int argc, char **argv) {
  const struct option table[] = {
      {"batch", no_argument, NULL, 'b'},
      {"log", required_argument, NULL, 'l'},
      {"diff", required_argument, NULL, 'd'},
      {"port", required_argument, NULL, 'p'},
      {"wave", required_argument, NULL, 'w'},
      {"image", required_argument, NULL, 'i'},
      {"help", no_argument, NULL, 'h'},
      {"trace", no_argument, NULL, 't'},
      {0, 0, NULL, 0},
  };
  int o;
  while ((o = getopt_long(argc, argv, "bl:d:p:w:i:ht", table, NULL)) != -1) {
    switch (o) {
    case 'b':
      TODO();
      // batch_mode = true;
      break;
    case 'l':
      log_file = optarg;
      break;
    case 'd':
      diff_en = true;
      ref_so = optarg;
      break;
    case 'p':
      TODO();
      // port = atoi(optarg);
      break;
    case 'w':
      wave_file = optarg;
      break;
    case 'i':
      image_file = optarg;
      break;
    case 't':
      trace_en = true;
      break;
    case 'h':
    default:
      printf("Usage: npc [OPTION...] \n"
             "  -b,--batch               run in batch mode\n"
             "  -l,--log FILE            log all instructions to FILE\n"
             "  -d,--diff FILE           perform differential test with "
             "reference image FILE\n"
             "  -p,--port PORT           run the server at PORT\n"
             "  -w,--wave FILE          dump waveform to FILE\n"
             "  -i,--image FILE         load image from FILE\n"
             "  -h,--help                display this help message\n");
      exit(0);
    }
  }
}

void NpcCore::welcome() {
  if(diff_en)
    Log("Differential testing enabled with reference image %s. "
        "This will significantly reduce the performance. "
        "If it is not necessary, you can turn it off in menuconfig.",
        ref_so);
  if(trace_en){
    Log("Trace: %s", ANSI_FMT("ON", ANSI_FG_GREEN));
    Log("Instruction trace enabled. This will significantly reduce the "
        "performance. If it is not necessary, you can turn it off in menuconfig.");
    }else{Log("Trace: %s", ANSI_FMT("OFF", ANSI_FG_RED));}
  
  // Log("Build time: %s, %s", __TIME__, __DATE__);
  printf("Welcome to riscv32e-NPC!\n");
  printf("For help, type \"help\"\n");
  // Log("Exercise: Please remove me in the source code and compile NPC
  // again."); assert(0);
}
