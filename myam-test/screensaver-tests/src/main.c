#include <am.h>

#include <klib.h>
#include <klib-macros.h>

#define W 400
#define H 300

void draw(uint32_t color){

    int w = io_read(AM_GPU_CONFIG).width/W;
    int h = io_read(AM_GPU_CONFIG).height/H;
    int block_size = w * h;
    uint32_t color_buf[block_size];
    assert((uint32_t)block_size <= LENGTH(color_buf));

    for (int i = 0; i < W; i ++) {
        for (int j = 0; j < H; j ++) {
            for (int k = 0; k < block_size; k ++) {
                color_buf[k] = color;
            }
            io_write(AM_GPU_FBDRAW, i * w, j * h, color_buf, w, h, false);
        }
    }
    io_write(AM_GPU_FBDRAW, 0, 0, NULL, 0, 0, true);



}

static bool has_kbd;
static bool exit_flag = false;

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

int color_reg[] = {0xff0000, 0x00ff00, 0x0000ff, 0xffff00, 0xff00ff, 0x00ffff};

int main() {
    ioe_init();
    int sec = 1;
    while (1) {
        has_kbd  = io_read(AM_INPUT_CONFIG).present;
        if (exit_flag) break;
        draw(color_reg[sec % 6]); 
        sec ++;
        while(io_read(AM_TIMER_UPTIME).us / 1000000 < sec*2) keyboard_exit();


    }
    return 0;
}

