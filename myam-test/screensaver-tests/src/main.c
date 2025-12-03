#include <am.h>

#include <klib.h>
#include <klib-macros.h>

#define N 256

void draw(uint32_t color){

    int w = io_read(AM_GPU_CONFIG).width/N;
    int h = io_read(AM_GPU_CONFIG).height/N;
    int block_size = w * h;
    uint32_t color_buf[block_size];
    assert((uint32_t)block_size <= LENGTH(color_buf));

    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            for (int k = 0; k < block_size; k ++) {
                color_buf[k] = color;
            }
            io_write(AM_GPU_FBDRAW, i * w, j * h, color_buf, w, h, false);
        }
    }
    io_write(AM_GPU_FBDRAW, 0, 0, NULL, 0, 0, true);



}

int main() {
    ioe_init();
    while (1) {
        draw(0xff0000); // Red
    }
    return 0;
}

