package encoder

import chisel3._
import chisel3.util._


class encoder823 extends Module {
    val io = IO( new Bundle {
        val sel = Input(UInt(8.W))
        val en = Input(Bool())
        val out = Output(UInt(3.W))
        val valid = Output(Bool())
        })

    val selen = Wire(UInt(8.W))
    val count = Wire(UInt(4.W))
    selen := Mux(io.en, io.sel, 0.U)
    count := PopCount(selen)
    io.valid := count =/= 0.U
    io.out := PriorityMux(Seq(
        (selen(7)===1.U) -> 7.U,
        (selen(6)===1.U) -> 6.U,
        (selen(5)===1.U) -> 5.U,
        (selen(4)===1.U) -> 4.U,    
        (selen(3)===1.U) -> 3.U,
        (selen(2)===1.U) -> 2.U,
        (selen(1)===1.U) -> 1.U,
        (selen(0)===1.U) -> 0.U
    ))
        
}