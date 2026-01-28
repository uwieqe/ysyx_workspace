#include <am.h>
#include "minirvEMU.h"
#include <klib.h>
#include <klib-macros.h>

#define DEFAULT_BINARY "mem.bin"
#define DEFAULT_MEM_SIZE 29


static bool has_kbd;
static bool exit_flag = false;
extern bool ishalt;

#define N 256

void draw(uint32_t color){

    int w = io_read(AM_GPU_CONFIG).width/N;
    int h = io_read(AM_GPU_CONFIG).height/N;
    int block_size = w * h;
    uint32_t color_buf[block_size];
    assert((uint32_t)block_size <= LENGTH(color_buf));

    int x = ((addr_vga - 0x20000000)/4) & 0xFF;
    int y = ((addr_vga - 0x20000000)/4) / 256;
    
    for (int k = 0; k < block_size; k ++) {
        color_buf[k] = color;
    }
    io_write(AM_GPU_FBDRAW, x * w, y * h, color_buf, w, h, false);

    io_write(AM_GPU_FBDRAW, 0, 0, NULL, 0, 0, true);

}

void keyboard_exit(){
    if (has_kbd) {
        while (1) {
            AM_INPUT_KEYBRD_T ev = io_read(AM_INPUT_KEYBRD);
            if (ev.keycode == AM_KEY_NONE) break;
            if (ev.keycode == AM_KEY_ESCAPE && ev.keydown) {
                exit_flag = true; // Set exit_flag to true to signal program termination
                printf("Escape key pressed. Exiting program.\n");
                break;
            }   
        }   
    }
}


int main(int argc, char *argv[]) {
    ioe_init();


    char *binary_file = DEFAULT_BINARY;
    uint32_t mem_size = DEFAULT_MEM_SIZE;

    init_memory(mem_size, binary_file);
    int cycle_count = 0;

    while (1) {
        has_kbd  = io_read(AM_INPUT_CONFIG).present;
        keyboard_exit();
        inst_cycle(cycle_count);
        cycle_count++;
        if(ishalt){
            printf("Program halted after %d cycles.\n", cycle_count);
            break;
        }
        //if(addr_vga != 0x00000000){
        //    draw(data_vga); 
        //    printf("VGA Draw at addr=0x%08x with data=0x%08x\n", addr_vga, data_vga);
        //}
        //if(R[10] == 0xFF && exit_flag){ // a0 == 255 and escape pressed
        //    printf("Program terminated.\n");
        //    break;
        //}
    }
    
    return 0;
}

