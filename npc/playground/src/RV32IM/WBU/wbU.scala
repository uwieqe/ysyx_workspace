package RV32IM.WBU

import chisel3._
import chisel3.util._

// 由idu提供的向pc gpr mem传递数据的选择信号
object pcDataType extends ChiselEnum {
    val pc4, aluResult = Value
}

object gprDataType extends ChiselEnum {
    val aluResult, memData ,pc, none = Value
}

object memDataType extends ChiselEnum {  // 读写memory时的数据类型
    val byte, byteU, halfWord, halfWordU,word, none = Value
}

class idu2wbuControlBundle extends Bundle {
    val pcDataSel = Input(pcDataType())
    val gprDataSel = Input(gprDataType())
    val gprControl = new gprBundle()
    val memDataSel = Input(memDataType())
    val memWriteEn = Input(Bool())
}

import RV32IM.LSU.memControlBundle

class wbu extends Module {
    val io = IO( new Bundle {
        val idu2wbuControl = new idu2wbuControlBundle
        val memControl = Flipped(new memControlBundle)
        val exuData = Input(UInt(32.W))
        val currentPC = Output(UInt(32.W))
        }
    )

    val pcReg = Module(new pc())
    val gprReg = Module(new gpr())

    val currentPC = pcReg.io.currentPC
    val aluResult = io.exuData

    // memReadData get
    io.memControl.memReadAddr := aluResult
    io.memControl.memReadLen := MuxLookup(io.idu2wbuControl.memDataSel , 0.U)(Seq(
        memDataType.byte -> 1.U,
        memDataType.byteU -> 1.U,
        memDataType.halfWord -> 2.U,
        memDataType.halfWordU -> 2.U,
        memDataType.word -> 4.U
    ))
    val memReadData = MuxLookup(io.idu2wbuControl.memDataSel , 0.U)(Seq(
        memDataType.byte -> Cat(Fill(24, io.memControl.memReadData(7)), io.memControl.memReadData(7,0)),
        memDataType.byteU -> Cat(Fill(24, 0.U), io.memControl.memReadData(7,0)),
        memDataType.halfWord -> Cat(Fill(16, io.memControl.memReadData(15)), io.memControl.memReadData(15,0)),
        memDataType.halfWordU -> Cat(Fill(16, 0.U), io.memControl.memReadData(15,0)),
        memDataType.word -> io.memControl.memReadData
    ))
    io.memControl.memReadEnable := (io.idu2wbuControl.memWriteEn === false.B & io.idu2wbuControl.memDataSel =/= memDataType.none)

    // pcReg update
    pcReg.io.nextPC := MuxLookup(io.idu2wbuControl.pcDataSel , (currentPC))(Seq(
        pcDataType.pc4 -> (currentPC + 4.U),
        pcDataType.aluResult -> aluResult
    ))

    // gprReg update
    gprReg.io <> io.idu2wbuControl.gprControl
    gprReg.io.wren := io.idu2wbuControl.gprDataSel =/= gprDataType.none
    gprReg.io.wrData := MuxLookup(io.idu2wbuControl.gprDataSel , 0.U)(Seq(
        gprDataType.aluResult -> aluResult,
        gprDataType.memData -> memReadData,
        gprDataType.pc -> (currentPC + 4.U)
    ))

    //memControl update
    io.memControl.memWriteAddr := aluResult
    io.memControl.memWriteData := MuxLookup(io.idu2wbuControl.memDataSel , 0.U)(Seq(
        memDataType.byte -> Cat(Fill(24, gprReg.io.rs2Data(7)), gprReg.io.rs2Data(7,0)),
        memDataType.byteU -> Cat(Fill(24, 0.U), gprReg.io.rs2Data(7,0)),
        memDataType.halfWord -> Cat(Fill(16, gprReg.io.rs2Data(15)), gprReg.io.rs2Data(15,0)),
        memDataType.halfWordU -> Cat(Fill(16, 0.U), gprReg.io.rs2Data(15,0)),
        memDataType.word -> gprReg.io.rs2Data
    ))
    io.memControl.memWriteLen := MuxLookup(io.idu2wbuControl.memDataSel , 0.U)(Seq(
        memDataType.byte -> 1.U,
        memDataType.byteU -> 1.U,
        memDataType.halfWord -> 2.U,
        memDataType.halfWordU -> 2.U,
        memDataType.word -> 4.U
    ))
    io.memControl.memWriteEnable := io.idu2wbuControl.memWriteEn

    io.currentPC := currentPC
    
}
