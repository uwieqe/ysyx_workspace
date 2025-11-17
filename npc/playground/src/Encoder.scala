package encoder

import chisel3._
import chisel3.util._

class Encoder823 extends Module {
    val io = IO(new Bundle {
        val in = Input(UInt(8.W))
        val en = Input(Bool())
        val out = Output(UInt(3.W))
    })

    val enmux = Wire(UInt(8.W))
    enmux := Mux(io.en, io.in, "b0000_0001".U)
    io.out := MuxCase(0.U, Seq(
        (enmux(7) === 1.U) -> 7.U,
        (enmux(6) === 1.U) -> 6.U,
        (enmux(5) === 1.U) -> 5.U,
        (enmux(4) === 1.U) -> 4.U,
        (enmux(3) === 1.U) -> 3.U,
        (enmux(2) === 1.U) -> 2.U,
        (enmux(1) === 1.U) -> 1.U,
        (enmux(0) === 1.U) -> 0.U,
    ))
}

class HEX2LED extends Module {
    val io = IO(new Bundle {
        val in = Input(UInt(4.W))
        val out = Output(UInt(7.W))
    })
}