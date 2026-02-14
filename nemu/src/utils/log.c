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

extern char *elf_file;
extern Elf32_Shdr symtab;
extern Elf32_Shdr strtab;
static int fcount = 0;

void log_fname(vaddr_t pc) {
  if (elf_file == NULL) {
    Log("No elf is given.");
    return;
  }

  FILE *fpsym = fopen(elf_file, "rb");
  FILE *fpstr = fopen(elf_file, "rb");
  Assert(fpsym, "Can not open '%s'", elf_file);

  Elf32_Sym sym;
  char *name;
  char *str = malloc(strtab.sh_size);
  fseek(fpstr, strtab.sh_offset, SEEK_SET);
  fread(str, strtab.sh_size, 1, fpstr);

  fseek(fpsym, symtab.sh_offset, SEEK_SET);
  int n = symtab.sh_size / symtab.sh_entsize;
  for (int i = 0; i < n; i++) {
    fread(&sym, sizeof(sym), 1, fpsym);
    if (sym.st_value == pc && ELF32_ST_TYPE(sym.st_info) == STT_FUNC) {
      name = str + sym.st_name;
      log_write(FMT_WORD ":", pc);
      for (int j = 0; j < fcount; j++) {
        log_write("  ");
      }
      log_write("call : %s\n", name);
      fcount++;
    }
  }
  free(str);
  fclose(fpstr);
  fclose(fpsym);
}

void log_fret(Decode *s, vaddr_t pc) {
  if (s->isa.isret) {
    fcount--;
    log_write(FMT_WORD ":", pc);
    for (int j = 0; j < fcount; j++) {
      log_write("  ");
    }
    log_write("ret\n");
  }
}

#endif
