package RV32IM.EXU

import chisel3._
import chisel3.util._
import RV32IM.IDU.exCode

class exuTop extends Module{
    val io = IO(new Bundle {
        val op1 = Input(UInt(32.W))
        val op2 = Input(UInt(32.W))
        val exFunc = Input(exCode())
        val res = Output(UInt(32.W))
    })

    io.res := MuxLookup(io.exFunc ,0.U)(
        Seq(
            exCode.add -> (io.op1 + io.op2)
        )
    )
}
