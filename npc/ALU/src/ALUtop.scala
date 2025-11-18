package ALU

import chisel3._
import chisel3.util._

class top extends Module {
    val io = IO( new Bundle {
        val A = Input(SInt(4.W))
        val B = Input(SInt(4.W))
        val sel = Input(UInt(3.W))
        val R = Output(SInt(4.W))
    }
    )

    val alu = Module(new sALU)

    alu.io.A := io.A
    alu.io.B := io.B
    alu.io.sel := io.sel
    io.R := alu.io.R
}