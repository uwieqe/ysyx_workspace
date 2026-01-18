package RV32IM.IFU

import chisel3._
import chisel3.util._
import chisel3.experimental.ExtModule

import RV32IM.LSU.ExtreadMem

class ifuTop extends Module{
    val io = IO(new Bundle {
        val pc = Input(UInt(32.W))
        val instr = Output(UInt(32.W))
    })
    val imem = Module(new ExtreadMem())
    imem.io.readAddr := io.pc
    imem.io.readLen := 4.U
    io.instr := imem.io.readData
}
