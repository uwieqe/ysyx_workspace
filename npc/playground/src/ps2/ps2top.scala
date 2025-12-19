package ps2

import chisel3._
import chisel3.util._
import upickle.implicits.key

class top extends Module{
    val io = IO( new Bundle {
        val ps2Clk = Input(Bool())
        val ps2Data = Input(Bool())
        val keycode = Output(UInt(8.W))
        val ready = Output(Bool())
        val overflow = Output(Bool())
        val seg0 = Output(UInt(8.W))
        val seg1 = Output(UInt(8.W))
        val seg2 = Output(UInt(8.W))
        val seg3 = Output(UInt(8.W))
        val seg4 = Output(UInt(8.W))
        val seg5 = Output(UInt(8.W))
        }
    )

    val keyboard = Module(new ps2KeyboardControl())
    val ps2Keycode2AscII = Module(new ps2Keycode2AscII())
    val ps2Counter = Module(new ps2Counter())
    val seg0 = Module(new bcd.bcd2seg())
    val seg1 = Module(new bcd.bcd2seg())
    val seg2 = Module(new bcd.bcd2seg())
    val seg3 = Module(new bcd.bcd2seg())
    val seg4 = Module(new bcd.bcd2seg())
    val seg5 = Module(new bcd.bcd2seg())



    seg0.io.bcd := keyboard.io.keycode(3,0)
    seg0.io.en := keyboard.io.keycode =/= 0.U
    seg1.io.bcd := keyboard.io.keycode(7,4)
    seg1.io.en := keyboard.io.keycode =/= 0.U

    // ascii code display
    ps2Keycode2AscII.io.keycode := keyboard.io.keycode
    ps2Keycode2AscII.io.isShifted := keyboard.io.isShifted
    seg2.io.bcd := ps2Keycode2AscII.io.ascii(3,0)
    seg2.io.en := keyboard.io.keycode =/= 0.U
    seg3.io.bcd := ps2Keycode2AscII.io.ascii(7,4)
    seg3.io.en := keyboard.io.keycode =/= 0.U

    // keycode count display
    ps2Counter.io.isBreak := keyboard.io.isBreak
    ps2Counter.io.keycode := keyboard.io.keycode
    seg4.io.bcd := ps2Counter.io.count(3,0)
    seg4.io.en := true.B
    seg5.io.bcd := ps2Counter.io.count(7,4)
    seg5.io.en := true.B

    io.seg0 := ~seg0.io.seg
    io.seg1 := ~seg1.io.seg
    io.seg2 := ~seg2.io.seg
    io.seg3 := ~seg3.io.seg
    io.seg4 := ~seg4.io.seg
    io.seg5 := ~seg5.io.seg
    
    keyboard.io.ps2Clk := io.ps2Clk
    keyboard.io.ps2Data := io.ps2Data
    keyboard.io.nextdata := true.B // always read data when available
    io.keycode := keyboard.io.keycode
    io.ready := keyboard.io.ready
    io.overflow := keyboard.io.overflow


}