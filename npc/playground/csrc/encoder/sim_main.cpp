#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"


int main(int argc, char** argv) {
    VerilatedContext* contextp = new VerilatedContext;
    contextp->commandArgs(argc, argv);
    Vtop* top = new Vtop{contextp};

	// === 波形追踪设置 ===
    Verilated::traceEverOn(true);           // 启用追踪
    VerilatedFstC* tfp = new VerilatedFstC; // 创建追踪对象
    top->trace(tfp, 99);                    // 追踪99层深度
    tfp->open("waveform.fst");              // 打开波形文件
    // ===================


    int max_cycles = 1000;

    while(contextp->time() < max_cycles) {
        int sel = rand() & 0b11111111;
        int en = rand() & 0b1;
        top->io_sw = sel;
        // top->io_en = en;
        top->eval();
        contextp->timeInc(1); 
        tfp->dump(contextp->time()); // 记录当前时间点的信号状态
    }
    tfp->close(); 
	delete tfp;
    delete top;
    delete contextp;
    return 0;
}
