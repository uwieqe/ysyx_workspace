#ifndef MINIRVEMU_H
#define MINIRVEMU_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#define BITMASK(bits) ((1ull << (bits)) - 1)
// similar to x[hi:lo] in verilog
#define BITS(x, hi, lo) (((x) >> (lo)) & BITMASK((hi) - (lo) + 1))
static inline int32_t signext32(uint32_t val, int n_bits) {
    int shift = 32 - n_bits;
    return (int32_t)((int32_t)(val << shift) >> shift);
}

extern uint32_t PC;
extern uint32_t R[16];
extern uint32_t * M;
extern uint32_t * RAM;
extern uint32_t addr_vga;
extern uint32_t data_vga;

void init_memory(uint32_t mem_size, char * filename);
void inst_cycle();

#endif
