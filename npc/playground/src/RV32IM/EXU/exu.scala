package RV32IM.EXU

import chisel3._
import chisel3.util._

object exCode extends ChiselEnum{
    val add ,sub ,mult ,divide = Value
}

object op1Code extends ChiselEnum{
    val rs1 ,pc ,zero= Value
}
object op2Code extends ChiselEnum{
    val rs2 ,imm ,zero= Value
}

class idu2exuControlBundle extends Bundle{
    val exFunc = Input(exCode())
    val op1Sel = Input(op1Code())
    val op2Sel = Input(op2Code())
}

class exu extends Module{
    val io = IO(new Bundle {
        val pc = Input(UInt(32.W))
        val rs1Data = Input(UInt(32.W))
        val rs2Data = Input(UInt(32.W))
        val imm = Input(UInt(32.W))
        val idu2exuControl = new idu2exuControlBundle()
        val exuResult = Output(UInt(32.W))
    })

    val op1 = Wire(UInt(32.W))
    val op2 = Wire(UInt(32.W))
    op1 := MuxLookup(io.idu2exuControl.op1Sel , 0.U)(Seq(
        op1Code.rs1 -> io.rs1Data,
        op1Code.pc -> io.pc
    ))
    op2 := MuxLookup(io.idu2exuControl.op2Sel , 0.U)(Seq(
        op2Code.rs2 -> io.rs2Data,
        op2Code.imm -> io.imm
    ))
    val aluResult = Wire(UInt(32.W))
    aluResult := MuxLookup(io.idu2exuControl.exFunc , 0.U)(Seq(
        exCode.add -> (op1 + op2),
        exCode.sub -> (op1 - op2),
        exCode.mult -> (op1 * op2),
        exCode.divide -> (op1 / op2)
    ))
    io.exuResult := aluResult
    

}
