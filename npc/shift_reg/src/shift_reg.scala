package shift_reg

import chisel3._
import chisel3.util._

class top extends Module {
    val io = IO( new Bundle {
        val seed = Input(UInt(8.W))
        val en = Input(Bool())
        val out = Output(UInt(8.W))
    }
    )

    val lfsr = Module(new LFSR)

    lfsr.io.seed := io.seed
    lfsr.io.en := io.en
    io.out := lfsr.io.out
}