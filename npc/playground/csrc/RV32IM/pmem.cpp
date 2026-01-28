
#include "pmem.h"
#include <assert.h>
#include <stdio.h>


static uint8_t pmem[PMAX_SIZE]{0};

static const uint32_t img [] = {
  0x100000b7,  // lui x1, 65536
  0x45678137,  // lui x2, 0x12345678
  0x00c000e7,  
  0b00000000000100000000000001110011,  // ebreak
};

uint8_t* guest_to_host(uint32_t paddr) { return pmem + paddr - PMEM_BASE; }
uint32_t host_to_guest(uint8_t *haddr) { return haddr - pmem + PMEM_BASE; }

void image_load(const char *img_file) {
  FILE *fp = fopen(img_file, "rb");
  if (fp == NULL) {
    printf("Can not open the image file %s\n", img_file);
    assert(0);
  }
  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);
  assert(size > 0);
  fseek(fp, 0, SEEK_SET); // rewind before reading
  size_t ret = fread(pmem, 1, size, fp);
  assert(ret == (size_t)size);
  fclose(fp);
  printf("Load image from %s, size = %lu bytes\n", img_file, ret);
}

int pmem_init(){
  //memcpy(guest_to_host(RESET_VECTOR), img, sizeof(img)); 
  return 0;
}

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
    if(address < PMEM_LEFT || address > PMEM_RIGHT) {
        printf("pmem_read out of bound: addr=0x%08x\n", address);
        return 0;
    }
    return host_read(guest_to_host(address), len); // 4字节对齐读取
}

extern "C" void pmem_write(uint32_t address, uint32_t data, uint32_t len){
    if(address < PMEM_LEFT || address > PMEM_RIGHT) {
        printf("pmem_write out of bound: addr=0x%08x\n", address);
        return;
    }
    host_write(guest_to_host(address), len, data);
}
