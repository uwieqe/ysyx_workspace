package ps2

import chisel3._
import chisel3.util._
import upickle.implicits.key

class top extends Module{
    val io = IO( new Bundle {
        val ps2Clk = Input(Bool())
        val ps2Data = Input(Bool())
        val nextdata = Input(Bool())
        val keycode = Output(UInt(8.W))
        val ready = Output(Bool())
        val overflow = Output(Bool())
        val seg0 = Output(UInt(8.W))
        val seg1 = Output(UInt(8.W))
        }
    )

    val keyboard = Module(new ps2KeyboardControl())
    val seg0 = Module(new bcd.bcd2seg())
    val seg1 = Module(new bcd.bcd2seg())

    seg0.io.bcd := keyboard.io.keycode(3,0)
    seg1.io.bcd := keyboard.io.keycode(7,4)

    io.seg0 := ~seg0.io.seg
    io.seg1 := ~seg1.io.seg
    
    keyboard.io.ps2Clk := io.ps2Clk
    keyboard.io.ps2Data := io.ps2Data
    keyboard.io.nextdata := io.nextdata
    io.keycode := keyboard.io.keycode
    io.ready := keyboard.io.ready
    io.overflow := keyboard.io.overflow


}