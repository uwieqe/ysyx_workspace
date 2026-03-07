
#include "pmem.h"
#include "common.h"
#include <assert.h>
#include <memory>
#include <stdio.h>
#include "core.h"

static uint8_t pmem[PMAX_SIZE]{0};

static const uint32_t img[] = {
    0x00000297, // auipc t0,0
    0x00028823, // sb  zero,16(t0)
    0x0102c503, // lbu a0,16(t0)
    0x00100073, // ebreak (used as nemu_trap)
    0xdeadbeef, // some data
};

void image_load(const char *img_file) {
  FILE *fp = fopen(img_file, "rb");
  if (fp == NULL) {
    Log("Can not open the image file %s\n", img_file);
    assert(0);
  }
  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);
  assert(size > 0);
  fseek(fp, 0, SEEK_SET); // rewind before reading
  size_t ret = fread(pmem, 1, size, fp);
  assert(ret == (size_t)size);
  fclose(fp);
  Log("Load image from %s, size = %lu bytes", img_file, ret);
}

uint8_t *guest_to_host(uint32_t paddr) { return pmem + paddr - PMEM_BASE; }
uint32_t host_to_guest(uint8_t *haddr) { return haddr - pmem + PMEM_BASE; }

int image_load_default() {
  memcpy(guest_to_host(RESET_VECTOR), img, sizeof(img));
  return 0;
}

static inline uint32_t host_read(void *addr, int len) {
  switch (len) {
  case 1:
    return *(uint8_t *)addr;
  case 2:
    return *(uint16_t *)addr;
  case 4:
    return *(uint32_t *)addr;
  default:
    assert(0);
    return 0;
  }
}

static inline void host_write(void *addr, int len, uint32_t data) {
  switch (len) {
  case 1:
    *(uint8_t *)addr = data;
    return;
  case 2:
    *(uint16_t *)addr = data;
    return;
  case 4:
    *(uint32_t *)addr = data;
    return;
  default:
    assert(0);
    return;
  }
}

bool out_of_bound = false;

bool in_pmem(uint32_t addr) { return addr >= PMEM_LEFT && addr <= PMEM_RIGHT; }

extern "C" uint32_t pmem_read_ifu(uint32_t address, int len) {
  if (in_pmem(address) == false) {
    global_core->show_info();
    printf("ifu:pmem_read out of bound address = " FMT_WORD "\n", address);
    return 0;
  }
  return host_read(guest_to_host(address), len); // 4字节对齐读取
}

extern "C" uint32_t pmem_read_lsu(uint32_t address, int len) {
  if (in_pmem(address) == false) {
    global_core->show_info();
    printf("lsu:pmem_read out of bound address = " FMT_WORD "\n", address);
    return 0;
  }
  return host_read(guest_to_host(address), len); // 4字节对齐读取
}

extern "C" void pmem_write(uint32_t address, uint32_t data, uint32_t len) {
  if (address < PMEM_LEFT || address > PMEM_RIGHT) {
    global_core->show_info();
    printf("pmem_write out of bound\n");
    return;
  }
  host_write(guest_to_host(address), len, data);
}

uint32_t paddr_read(uint32_t address, int len) {
  if (in_pmem(address))
    return host_read(guest_to_host(address), len);
  global_core->show_info();
  printf("core:pmem_read out of bound address = " FMT_WORD "\n", address);
  return 0;
}

void paddr_write(uint32_t address, uint32_t data, uint32_t wmask) {
  if (in_pmem(address))
    host_write(guest_to_host(address), wmask, data);
  global_core->show_info();
  printf("core:pmem_wrte out of bound address = " FMT_WORD "\n", address);
  return;
}
