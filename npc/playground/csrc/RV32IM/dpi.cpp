
#include "pmem.h"

uint32_t dpi_readmem(uint32_t address, int len){
    return pmem_read(address, len);
}
void dpi_writemem(uint32_t address, uint32_t data, uint32_t wmask){
    pmem_write(address, data, wmask);
}
