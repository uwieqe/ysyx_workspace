#include <isa.h>
#include <cpu/difftest.h>
#include <difftest-def.h>
#include "../local-include/reg.h"

#define NR_GPR MUXDEF(CONFIG_RVE, 16, 32)
struct diff_context_t {
  word_t gpr[MUXDEF(CONFIG_RVE, 16, 32)];
};

void diff_get_regs(void *diff_context) {
  struct diff_context_t *ctx = (struct diff_context_t *)diff_context;
  for (int i = 0; i < NR_GPR; i++) {
    ctx->gpr[i] = gpr(i);
  }
}
void diff_set_regs(void *diff_context) {
  struct diff_context_t *ctx = (struct diff_context_t *)diff_context;
  for (int i = 0; i < NR_GPR; i++) {
    gpr(i) = ctx->gpr[i];
  }
}

void isa_reg_cpy(void *dut, bool direction) {
  if (direction == DIFFTEST_TO_REF) {
  diff_set_regs(dut);
  } else if (direction == DIFFTEST_TO_DUT) {
  diff_get_regs(dut);
  } else {
    panic("direction wrong");
  }
}
