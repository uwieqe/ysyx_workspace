package ALU

import chisel3._
import chisel3.util._

class sALU extends Module {
    val io = IO( new Bundle {
        val A = Input(SInt(4.W))
        val B = Input(SInt(4.W))
        val sel = Input(UInt(3.W))
        val R = Output(SInt(4.W))
    }
    )
    val A = RegInit(0.S(4.W))
    val B = RegInit(0.S(4.W))
    val sel = RegInit(0.U(3.W))

    A := io.A
    B := io.B
    sel := io.sel
    
    io.R := MuxLookup(sel, 0.S(4.W))(Seq(
        0.U -> (A + B),
        1.U -> (A - B),
        2.U -> (~A),
        3.U -> (A & B),
        4.U -> (A | B),
        5.U -> (A ^ B),
        6.U -> (A < B).asSInt,
        7.U -> (A === B).asSInt
    ))



}