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

    int max_cycles = 1000;
    reset(10);
    while(contextp->time() < max_cycles) {
        int sel = rand() & 0b111;
        int A = rand() & 0b1111;
        int B = rand() & 0b1111;
        top->io_sel = sel;
        top->io_A = A;
        top->io_B = B;
        single_cycle();
    }
    tfp->close(); 
	delete tfp;
    delete top;
    delete contextp;
    return 0;
}
