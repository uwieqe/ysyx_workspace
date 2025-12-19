package bcd

import chisel3._
import chisel3.util._

class bcd2seg extends Module {
    val io = IO( new Bundle {
        val en = Input(Bool())
        val bcd = Input(UInt(4.W))
        val seg = Output(UInt(8.W))
    })

    val seg = Wire(UInt(8.W))

    

    seg := MuxLookup(io.bcd , "b00000000".U(8.W))(Seq(
        0.U -> "b11111100".U(8.W),
        1.U -> "b01100000".U(8.W),
        2.U -> "b11011010".U(8.W),
        3.U -> "b11110010".U(8.W),
        4.U -> "b01100110".U(8.W),
        5.U -> "b10110110".U(8.W),
        6.U -> "b10111110".U(8.W),
        7.U -> "b11100000".U(8.W),
        8.U -> "b11111110".U(8.W),
        9.U -> "b11100110".U(8.W),
        10.U -> "b11101110".U(8.W),
        11.U -> "b01111010".U(8.W),
        12.U -> "b00011010".U(8.W),
        13.U -> "b01111010".U(8.W),
        14.U -> "b11011110".U(8.W),
        15.U -> "b10001110".U(8.W)
    ))

    io.seg := Mux(io.en , seg , "b00000000".U(8.W))

}