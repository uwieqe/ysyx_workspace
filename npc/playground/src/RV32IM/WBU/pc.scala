package RV32IM.WBU

import chisel3._
import chisel3.util._

class pcBundle(width : Int = 32) extends Bundle{
    val currentPC = Output(UInt(width.W))
    val nextPC = Input(UInt(width.W))
}

class pc (
    width : Int = 32
    ,startaddress : Long = 0x0000_0000L
) extends Module {
    val io = IO(
        new pcBundle(width)
    )

    val pcReg = RegInit(startaddress.U(width.W))

    pcReg := io.nextPC

    io.currentPC := pcReg

}


