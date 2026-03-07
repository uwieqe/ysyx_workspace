#include <stdio.h>
#include "core.h"

const char *regs[] = {"x0", "ra", "sp",  "gp",  "tp", "t0", "t1", "t2",
                      "s0", "s1", "a0",  "a1",  "a2", "a3", "a4", "a5",
                      "a6", "a7", "s2",  "s3",  "s4", "s5", "s6", "s7",
                      "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6"};

void reg_display() {
  for (int i = 0; i < sizeof(regs) / sizeof(regs[0]); i++) {
    printf("%s: 0x%08x\t", regs[i], get_gpr(global_core->top ,i));
    if ((i + 1) % 8 == 0) {
      printf("\n");
    }
  }
  printf("pc: 0x%08x\n", get_pc(global_core->top));
}

word_t isa_reg_str2val(const char *s, bool *success) {
  for(int i = 0; i < sizeof(regs)/sizeof(regs[0]); i++){
    if(strcmp(s, regs[i]) == 0){
      *success = true;
      return get_gpr(global_core->top ,i);
    }
  }
  if(strcmp(s, "pc") == 0){
    *success = true;
    return get_pc(global_core->top);
  }
  printf("Unknown register: %s\n", s);
  *success = false;
  return 0;
}
