package shift_reg

import chisel3._
import chisel3.util._
import bcd._

class top extends Module {
    val io = IO( new Bundle {
        val seed = Input(UInt(8.W))
        val en = Input(Bool())
        val out = Output(UInt(8.W))
        val show = Input(Bool())
        val seg1 = Output(UInt(8.W))
        val seg2 = Output(UInt(8.W))

    }
    )

    val lfsr = Module(new LFSR)
    val bcd2seg1 = Module(new bcd2seg)
    val bcd2seg2 = Module(new bcd2seg)

    val high_nibble = Wire(UInt(4.W))
    val low_nibble = Wire(UInt(4.W))
    val reg_seg1 = RegInit(0.U(8.W))
    val reg_seg2 = RegInit(0.U(8.W))

    lfsr.io.seed := io.seed
    lfsr.io.en := io.en
    io.out := lfsr.io.out

    high_nibble := lfsr.io.out(7,4)
    low_nibble := lfsr.io.out(3,0)

    bcd2seg1.io.bcd := high_nibble
    bcd2seg2.io.bcd := low_nibble

    reg_seg1 := Mux(io.show, ~bcd2seg1.io.seg, reg_seg1)
    reg_seg2 := Mux(io.show, ~bcd2seg2.io.seg, reg_seg2)
    io.seg1 := reg_seg1
    io.seg2 := reg_seg2
}