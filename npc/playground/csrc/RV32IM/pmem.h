#ifndef PMEM_H
#define PMEM_H
#include<stdint.h>
#include<assert.h>
#include<string.h>
#define PMAX_SIZE 0x8000000
#define PMEM_BASE 0x80000000
#define RESET_VECTOR PMEM_BASE
#define PMEM_LEFT PMEM_BASE
#define PMEM_RIGHT (PMEM_BASE + PMAX_SIZE - 1)

int image_load_default();
void image_load(const char *img_file);

uint8_t* guest_to_host(uint32_t paddr) ;
uint32_t host_to_guest(uint8_t *haddr) ;

extern bool out_of_bound;
bool in_pmem(uint32_t addr) ;

extern "C" uint32_t pmem_read_ifu(uint32_t address, int len);
extern "C" uint32_t pmem_read_lsu(uint32_t address, int len);
extern "C" void pmem_write(uint32_t address, uint32_t data, uint32_t wmask);

extern "C" uint32_t paddr_read(uint32_t address, int len);
extern "C" void paddr_write(uint32_t address, uint32_t data, uint32_t wmask);


#endif // PMEM_H
