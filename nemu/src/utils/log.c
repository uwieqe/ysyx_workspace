/***************************************************************************************
 * Copyright (c) 2014-2024 Zihao Yu, Nanjing University
 *
 * NEMU is licensed under Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan
 * PSL v2. You may obtain a copy of Mulan PSL v2 at:
 *          http://license.coscl.org.cn/MulanPSL2
 *
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY
 * KIND, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
 * NON-INFRINGEMENT, MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 *
 * See the Mulan PSL v2 for more details.
 ***************************************************************************************/

#include "cpu/decode.h"
#include "debug.h"
#include "macro.h"
#include "stdio.h"
#include "utils.h"
#include <common.h>
#include <elf.h>

extern uint64_t g_nr_guest_inst;

#ifndef CONFIG_TARGET_AM
FILE *log_fp = NULL;

void init_log(const char *log_file) {
  log_fp = stdout;
  if (log_file != NULL) {
    FILE *fp = fopen(log_file, "w");
    Assert(fp, "Can not open '%s'", log_file);
    log_fp = fp;
  }
  Log("Log is written to %s", log_file ? log_file : "stdout");
}

bool log_enable() {
  return MUXDEF(CONFIG_TRACE,
                (g_nr_guest_inst >= CONFIG_TRACE_START) &&
                    (g_nr_guest_inst <= CONFIG_TRACE_END),
                false);
}

#ifdef CONFIG_FTRACE
typedef struct {
  vaddr_t spc;
  vaddr_t epc;
  char name[128];
} Ftraceframe;
extern Ftraceframe ftracetab[128];
extern int frame_size;
static int frame_stack_idx = 0;

typedef struct {
  int tabidx;
  vaddr_t return_pc;
} Callinfo;

#define STACK_SIZE 1024
Callinfo callstack[STACK_SIZE];

static int find_func_addr(vaddr_t addr) {
  for (int i = 0; i < frame_size; i++) {
    if (addr >= ftracetab[i].spc && addr < ftracetab[i].epc)
      return i;
  }
  return -1;
}

// static int find_ret_addr(vaddr_t addr) {
//   Assert(frame_stack_idx > 0, "wtf!!! there are not any info in callstack");
//   for (int i = 0; i < frame_stack_idx; i++) {
//     if (addr == callstack[i].return_pc)
//       return callstack[i].tabidx;
//   }
//   return -1;
// }

void log_ftrace(Decode *s) {

  vaddr_t pc = s->pc;
  vaddr_t fpc = s->dnpc;
  vaddr_t rpc = s->snpc;

  if (s->isa.isret) {
    // int retab_idx = find_ret_addr(fpc);
    int retab_idx = find_func_addr(pc);
    log_write("0x" FMT_WORD "", pc);
    for (int i = 0; i < frame_stack_idx - 1; i++) {
      log_write("  ");
    }
    log_write("ret : %s [" FMT_WORD "]\n", ftracetab[retab_idx].name,
              ftracetab[retab_idx].spc);
    frame_stack_idx--;
  } else if (s->isa.iscall) {
    int ctab_idx = find_func_addr(fpc);
    log_write("0x" FMT_WORD "", pc);
    for (int i = 0; i < frame_stack_idx; i++) {
      log_write("  ");
    }
    log_write("call : %s [" FMT_WORD "]\n", ftracetab[ctab_idx].name,
              ftracetab[ctab_idx].spc);
    Assert(frame_stack_idx < STACK_SIZE, "stack too small");
    callstack[frame_stack_idx].return_pc = rpc; // no implenment pop stack well
    callstack[frame_stack_idx].tabidx = ctab_idx;
    frame_stack_idx++;
  }
}
#endif

#endif
