#include "VcpuTop.h"
#include "VcpuTop___024root.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include "pmem.h"
#include <stdio.h>

extern "C" void handle_ebreak(){
    printf("EBREAK encountered. Simulation halted.\n");
    exit(0);
}

// 用函数替代宏
uint32_t get_gpr(VcpuTop* top, int n) {
    if (n == 0) return 0;
    auto root = top->rootp;
    switch(n) {
        case 1: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_1;
        case 2: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_2;
        case 3: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_3;
        case 4: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_4;
        case 5: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_5;
        case 6: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_6;
        case 7: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_7;
        case 8: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_8;
        case 9: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_9;
        case 10: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_10;
        case 11: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_11;
        case 12: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_12;
        case 13: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_13;
        case 14: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_14;
        case 15: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_15;
        case 16: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_16;
        case 17: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_17;
        case 18: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_18;
        case 19: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_19;
        case 20: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_20;
        case 21: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_21;
        case 22: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_22;
        case 23: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_23;
        case 24: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_24;
        case 25: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_25;
        case 26: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_26;
        case 27: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_27;
        case 28: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_28;
        case 29: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_29;
        case 30: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_30;
        case 31: return root->cpuTop__DOT__wbu__DOT__gprReg__DOT__regVec_31;
        default: return 0;
    }
}


int main(int argc, char **argv) {

    VerilatedContext* contextp = new VerilatedContext;
    contextp->commandArgs(argc, argv);
    VcpuTop* top = new VcpuTop{contextp};
    	// === 波形追踪设置 ===
    Verilated::traceEverOn(true);           // 启用追踪
    VerilatedFstC* tfp = new VerilatedFstC; // 创建追踪对象
    top->trace(tfp, 99);                    // 追踪99层深度
    tfp->open("waveform.fst");              // 打开波形文件

    auto single_cycle = [&]() {
        top->clock = 0; top->eval();
        contextp->timeInc(1); 
        tfp->dump(contextp->time()); // 记录当前时间点的信号状
        top->clock = 1; top->eval();
        contextp->timeInc(1); 
        tfp->dump(contextp->time()); // 记录当前时间点的信号状
    };
    auto reset = [&](int n) {
        top->reset = 1;
        while (n -- > 0) single_cycle();
        top->reset = 0;
    };
    
    image_load("/home/uwieiq/IC-learn/ysyx-workbench/npc/playground/resources/bin/mem.bin");
    pmem_init();
    printf("Memory initialized.\n");

    printf("pc = 0x%08x\n", top->io_pc);
    reset(5);
    printf("Reset done.\n");
    int cycle = 0;
    while (1){
        printf("Cycle %d: pc = 0x%08x instr = 0x%08x", cycle, top->io_pc, top->io_instr);
        for(int i = 0; i < 16; i++) {
            printf(" R[%d]=%d", i, get_gpr(top, i));
        }
        printf("\n");
        single_cycle();
        cycle ++;
        if(cycle > 6030) {
            printf("Timeout! Simulation halted.\n");
            break;
        }
    }


    tfp->close();
    delete top;
    delete contextp;
    delete tfp;
    return 0;
}

