package RV32IM.WBU

import chisel3._
import chisel3.util._

class pcControl (
    width : Int = 32
    ,startaddress : Long = 0x8000_0000L
) extends Module {
    val io = IO(new Bundle {
        val currentPC = Output(UInt(width.W))
        val isJump = Input(Bool())
        val nextPC = Input(UInt(width.W))
    })

    val pcReg = RegInit(startaddress.U(width.W))

    pcReg := Mux(io.isJump ,io.nextPC ,pcReg + 4.U)

    io.currentPC := pcReg

}


