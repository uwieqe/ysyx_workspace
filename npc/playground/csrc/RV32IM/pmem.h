#ifndef PMEM_H
#define PMEM_H
#include<stdint.h>
#include<assert.h>
#include<string.h>
#define PMAX_SIZE 0x8000000
#define PMEM_BASE 0x80000000
#define RESET_VECTOR PMEM_BASE

int pmem_init();

uint32_t pmem_read(uint32_t address, int len);
void pmem_write(uint32_t address, uint32_t data, uint32_t wmask);

#endif // PMEM_H
