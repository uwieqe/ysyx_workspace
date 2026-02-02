#include "VcpuTop.h"
#include "VcpuTop___024root.h"
#include "verilated.h"
#include "verilated_fst_c.h"

#include "pmem.h"
#include "monitor.h"
#include <stdio.h>

bool is_ebreak = false;

extern "C" void handle_ebreak(){
    global_monitor->show_info();
    printf("EBREAK encountered. Simulation halted.\n");
    is_ebreak = true;
}

Monitor *global_monitor = nullptr;

int main(int argc, char **argv) {
    Monitor monitor(argc, argv);
    global_monitor = &monitor;
    monitor.init();
    monitor.engine_start();
    return monitor.is_exit_status_bad();
}

