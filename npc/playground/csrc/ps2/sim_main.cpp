#include "Vtop.h"
#include "verilated.h"
#include "verilated_fst_c.h"
#include <bitset>
#include <iostream>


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

    int k_clk,k_data;

    auto ps2_keyboard_model = [&](int code){
        int code_bits = code & 0xFF;  // 确保只取低 8 位
        int start_bit = 0;
        int stop_bit = 1;
        
        // 计算奇偶校验位：统计 code_bits 中 1 的个数
        int parity = 0;
        for (int i = 0; i < 8; i++) {
            parity ^= (code_bits >> i) & 1;  // 异或归约（xor reduction）
        }
        int parity_bit = ~parity & 1;  // 奇校验：取反并只保留最低位
        
        // 构建 11 位发送缓冲区：start(1) + data(8) + parity(1) + stop(1)
        int send_buffer = (stop_bit << 10) | (parity_bit << 9) | (code_bits << 1) | start_bit;
        std::cout << "send_buffer: 0b" << std::bitset<11>(send_buffer) << "\n";
        
        // 发送 11 个位
        for (int i = 0; i < 11; i++) {
            // 设置 ps2_data
            k_data = (send_buffer >> i) & 1;
            top->io_ps2Data = k_data;

            k_clk = 1;
            top->io_ps2Clk = k_clk;
            
            // 10个时钟周期后拉低 ps2_clk
            for (int j = 0; j < 10; j++)
            {
                single_cycle();
            }

            k_clk = 0;
            top->io_ps2Clk = k_clk;

            for (int j = 0; j < 10; j++)
            {
                single_cycle();
            }


        }
    };

    int max_cycles = 2000;
    reset(10);
    top->io_nextdata = 0;
    while(contextp->time() < max_cycles) {
        ps2_keyboard_model(0x1C); // 发送 'A' 键的扫描码
        if(top->io_ready) {
            top->io_nextdata = 1; 
            single_cycle();
            printf("Time %lld: Received data: 0x%02X\n", contextp->time(), top->io_keycode);
            top->io_nextdata = 0;
        }else 
        {
            top->io_nextdata = 0;
        }
        
        single_cycle();
    }
    tfp->close(); 
	delete tfp;
    delete top;
    delete contextp;
    return 0;
}
