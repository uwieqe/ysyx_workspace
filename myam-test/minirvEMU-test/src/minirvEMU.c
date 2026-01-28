#include "minirvEMU.h"
#include <klib.h>
#include <klib-macros.h>

uint32_t PC = 0;
uint32_t R[16] = {0};
uint32_t * M;
uint32_t * RAM;
uint32_t addr_vga = 0x00000000;
uint32_t data_vga = 0x00000000;
bool ishalt = false;


void init_memory(uint32_t mem_size, char * filename){
    size_t cap_words = (size_t)1u << mem_size;
    size_t cap_bytes = cap_words * sizeof(uint32_t);
    M = (uint32_t *)malloc(sizeof(uint32_t)*(1u<<mem_size));
    RAM = (uint32_t *)malloc(sizeof(uint32_t)*(1u<<mem_size));
    
    if(!M || !RAM){
        perror("Memory allocation failed\n");
        return;
    }

    FILE * file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file\n");
        return;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    size_t i = 0;
    uint8_t buf[4];
    assert(file_size <= cap_bytes && "Binary file size exceeds memory capacity");
    while (i < file_size) {
        size_t bytes_read = fread(buf, 1, 4, file);
        if (bytes_read == 0) {
            break; // End of file or read error
        }
        
        if (buf == NULL) {
            perror("Error reading file\n");
            break;
        }

        uint32_t word = 0;
        for (size_t j = 0; j < bytes_read; j++) {
            word |= ((uint32_t)buf[j]) << (8 * j);
        }

        M[i / 4] = word;
        RAM[i / 4] = word;
        i += bytes_read;

    }


    for(size_t j = 0; j < 16; j++){
        printf("M[%zu] = 0x%08x\n", j, M[j]);
    }


    printf("Loading binary file of size %ld bytes\n", file_size);
    printf("Memory initialized with %zu bytes (%zu words)\n", cap_bytes, cap_words);

    fclose(file);
}


void inst_cycle(int cycle_num){
    uint32_t p = M[BITS(PC,31,2)];
    uint8_t opcode = BITS(p,6,0);
    uint8_t rd = BITS(p,11,7);
    uint8_t funct3 = BITS(p,14,12);
    uint8_t rs1 = BITS(p,19,15);
    uint8_t rs2 = BITS(p,24,20);
    uint8_t funct7 = BITS(p,31,25);
    int32_t imm_12 = signext32(BITS(p,31,20), 12);
    int32_t imm_20 = signext32(BITS(p,31,12), 20)<<12;
    int32_t imm_12_store = signext32((BITS(p,31,25)<<5) | BITS(p,11,7), 12);

    addr_vga = 0x00000000;
    data_vga = 0x00000000;

    printf("Cycle %d: pc = 0x%08x instr = 0x%08x", cycle_num, PC, p);
    for(int i = 0; i < 16; i++){
        printf(" R[%d]=%d", i, R[i]);
    }
    printf("\n");

    if(opcode == 0b0010011 && funct3 == 0b000){
        // addi
        int32_t lhs = (int32_t)R[rs1];
        int32_t res = lhs + imm_12; // 保持符号
        R[rd] = (uint32_t)res;
        //printf("ADDI: R[%d]=%d\n", rd, R[rd]);
        PC += 4;
    }else if(opcode == 0b1100111 && funct3 == 0b000){
        // jalr
        uint32_t return_addr = PC + 4;
        int32_t lhs = (int32_t)R[rs1];
        int32_t res = lhs + imm_12; // 保持符号
        PC = (uint32_t)res ;
        R[rd] = return_addr;
        //printf("JALR: R[%d]=%d next_PC=0x%08x\n", rd, R[rd], PC);
    }else if(opcode == 0b0110111){
        // lui
        R[rd] = (uint32_t)imm_20;
        //printf("LUI: R[%d]=%d\n", rd, R[rd]);
        PC += 4;
    }else if(opcode == 0b0110011 && funct3 == 0b000 && funct7 == 0b0000000){
        // add
        int32_t lhs = (int32_t)R[rs1];
        int32_t rhs = (int32_t)R[rs2];
        int32_t res = lhs + rhs; // 保持符号
        R[rd] = (uint32_t)res;
        //printf("ADD: R[%d]=%d\n", rd, R[rd]);
        PC += 4;
    }else if(opcode == 0b0000011 && funct3 == 0b010){
        // lw
        int32_t base = (int32_t)R[rs1];
        int32_t addr = base + imm_12;
        R[rd] = RAM[addr / 4];
        //printf("LW: R[%d]=%d from addr=0x%08x\n", rd, R[rd], addr);
        PC += 4;
    }else if(opcode == 0b0100011 && funct3 == 0b010){
        // sw
        int32_t base = (int32_t)R[rs1];
        int32_t addr = base + imm_12_store;
        if(addr >= 0x20000000 && addr <= 0x20040000){
            addr_vga = addr;
            data_vga = R[rs2];
            //printf("SW to VGA: R[%d]=%d to addr_vga=0x%08x\n", rs2, R[rs2], addr_vga);
        }else{
            addr_vga = 0x00000000;
            data_vga = 0x00000000;
            RAM[addr / 4] = R[rs2];
            //printf("SW: R[%d]=%d to addr=0x%08x\n", rs2, R[rs2], addr);
        }
        PC += 4;
    }else if(opcode == 0b0000011 && funct3 == 0b100){
        // lbu
        int32_t base = (int32_t)R[rs1];
        int32_t addr = base + imm_12;
        uint8_t byte_offset = addr %4;
        uint8_t byte_val = (RAM[addr / 4] >> (8 * byte_offset)) & 0xFF;
        R[rd] = (uint32_t)byte_val;
        //printf("LBU: R[%d]=%d from addr=0x%08x\n", rd, R[rd], addr);
        PC += 4;
    }else if(opcode == 0b0100011 && funct3 == 0b000){
        // sb
        int32_t base = (int32_t)R[rs1];
        int32_t addr = base + imm_12_store;
        uint8_t byte_offset = addr %4;
        uint32_t mask = 0xFFu << (8 * byte_offset);
        RAM[addr / 4] = (RAM[addr / 4] & ~mask) | ((R[rs2] & 0xFFu) << (8 * byte_offset));
        //printf("SB: R[%d]=%d to addr=0x%08x\n", rs2, R[rs2], addr);
        PC += 4;
    }else if(opcode == 0b1110011 && imm_12 == 1){
        // ebreak
        R[10] = 0xFF; // a0 = 255
        //printf("EBREAK: R[10]=%d\n", R[10]);
        ishalt = true;
    }else{
        //printf("Unknown instruction at PC=0x%08x: 0x%08x\n", PC, p);
        PC +=4;
    }
    R[0] = 0; // x0 is always 0

    
}
