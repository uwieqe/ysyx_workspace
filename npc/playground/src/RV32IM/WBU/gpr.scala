package RV32IM.WBU

import chisel3._
import chisel3.util._

class gprBundle extends Bundle{
    val rs1Address = Input(UInt(5.W))   
    val rs1Data = Output(UInt(32.W))
    val rs2Address = Input(UInt(5.W))   
    val rs2Data = Output(UInt(32.W))
    val wren = Input(Bool())
    val rdAddress = Input(UInt(5.W))
    val wrData = Input(UInt(32.W))
}

class gpr extends Module{
    val io = IO{
        new gprBundle
    }

    val regVec = RegInit(VecInit(Seq.fill(16)(0.U(32.W))))
    

    io.rs1Data := regVec(io.rs1Address)
    io.rs2Data := regVec(io.rs2Address)

    when(io.wren){
        regVec(io.rdAddress) := io.wrData
        regVec(0) := 0.U
    }

}
