package shift_reg

import chisel3._
import chisel3.util._


class LFSR extends Module {
    val io = IO( new Bundle{
        val seed = Input(UInt(8.W))
        val en = Input(Bool())
        val out = Output(UInt(8.W))
    })
    val shift_reg = RegInit(0.U(8.W))

    val feedback = shift_reg(4) ^ shift_reg(3) ^ shift_reg(2) ^ shift_reg(0)
    shift_reg := Mux(io.en, io.seed, Cat(feedback, shift_reg(7,1)))
    io.out := shift_reg
}