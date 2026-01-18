
#include "pmem.h"

static uint8_t pmem[PMAX_SIZE]{0};

static const uint32_t img [] = {
  0x00000297,  // auipc t0,0
  0x00028823,  // sb  zero,16(t0)
  0x0102c503,  // lbu a0,16(t0)
  0x00100073,  // ebreak (used as nemu_trap)
  0xdeadbeef,  // some data
};

int pmem_init(){
   memcpy(guest_to_host(RESET_VECTOR), img, sizeof(img)); 
}

uint8_t* guest_to_host(uint32_t paddr) { return pmem + paddr - PMEM_BASE; }
uint32_t host_to_guest(uint8_t *haddr) { return haddr - pmem + PMEM_BASE; }

static inline uint32_t host_read(void *addr, int len) {
  switch (len) {
    case 1: return *(uint8_t  *)addr;
    case 2: return *(uint16_t *)addr;
    case 4: return *(uint32_t *)addr;
    default: assert(0); return 0;
  }
}

static inline void host_write(void *addr, int len, uint32_t data) {
  switch (len) {
    case 1: *(uint8_t  *)addr = data; return;
    case 2: *(uint16_t *)addr = data; return;
    case 4: *(uint32_t *)addr = data; return;
    default: assert(0); return;
  }
}

extern "C" uint32_t pmem_read(uint32_t address, int len){
    return host_read(guest_to_host(address), len);
}

extern "C" void pmem_write(uint32_t address, uint32_t data, uint32_t len){
    host_write(guest_to_host(address), len, data);
}
