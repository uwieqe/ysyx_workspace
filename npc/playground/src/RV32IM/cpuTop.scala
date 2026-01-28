package RV32IM

import chisel3._
import chisel3.util._



class cpuTop extends Module{
    val io = IO(new Bundle {
        val pc = Output(UInt(32.W))
        val instr = Output(UInt(32.W))
        val aluResult = Output(UInt(32.W))
    })
   
    val ifu = Module(new IFU.ifu())
    val idu = Module(new IDU.idu())
    val exu = Module(new EXU.exu())
    val lsu = Module(new LSU.memControl())
    val wbu = Module(new WBU.wbu())

    io.pc := wbu.io.currentPC
    io.instr := ifu.io.instr
    io.aluResult := exu.io.exuResult

    ifu.io.pc := wbu.io.currentPC

    idu.io.iduControl.idu2wbuControl.gprControl.rs1Data := DontCare
    idu.io.iduControl.idu2wbuControl.gprControl.rs2Data := DontCare

    idu.io.instr := ifu.io.instr

    exu.io.idu2exuControl := idu.io.iduControl.idu2exuControl
    exu.io.rs1Data := wbu.io.idu2wbuControl.gprControl.rs1Data
    exu.io.rs2Data := wbu.io.idu2wbuControl.gprControl.rs2Data
    exu.io.imm := idu.io.imm
    exu.io.pc := wbu.io.currentPC

    wbu.io.idu2wbuControl.gprDataSel := idu.io.iduControl.idu2wbuControl.gprDataSel
    wbu.io.idu2wbuControl.memDataSel := idu.io.iduControl.idu2wbuControl.memDataSel
    wbu.io.idu2wbuControl.pcDataSel := idu.io.iduControl.idu2wbuControl.pcDataSel

    wbu.io.idu2wbuControl.gprControl.rdAddress := idu.io.iduControl.idu2wbuControl.gprControl.rdAddress
    wbu.io.idu2wbuControl.gprControl.wren := DontCare
    wbu.io.idu2wbuControl.gprControl.wrData := DontCare
    wbu.io.idu2wbuControl.gprControl.rs1Address := idu.io.iduControl.idu2wbuControl.gprControl.rs1Address
    wbu.io.idu2wbuControl.gprControl.rs2Address := idu.io.iduControl.idu2wbuControl.gprControl.rs2Address
    wbu.io.idu2wbuControl.memWriteEn := idu.io.iduControl.idu2wbuControl.memWriteEn
    
    wbu.io.exuData := exu.io.exuResult

    lsu.io.memReadEnable := wbu.io.memControl.memReadEnable
    lsu.io.memReadAddr := wbu.io.memControl.memReadAddr
    lsu.io.memReadLen := wbu.io.memControl.memReadLen
    wbu.io.memControl.memReadData := lsu.io.memReadData

    lsu.io.memWriteEnable := wbu.io.memControl.memWriteEnable
    lsu.io.memWriteAddr := wbu.io.memControl.memWriteAddr
    lsu.io.memWriteData := wbu.io.memControl.memWriteData
    lsu.io.memWriteLen := wbu.io.memControl.memWriteLen



}
