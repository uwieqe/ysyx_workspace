package RV32IM.IFU

import chisel3._
import chisel3.util._

class ifuTop extends Module{
    val io = IO(new Bundle {
        val pc = Input(UInt(32.W))
        val instr = Output(UInt(32.W))
    })
}
