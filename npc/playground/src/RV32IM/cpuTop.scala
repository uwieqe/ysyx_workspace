package RV32IM

import chisel3._
import chisel3.util._



class cpuTop extends Module{
    val io = IO(new Bundle {

    })
    
    val ifu = Module(new IFU.ifuTop())
    val idu = Module(new IDU.iduTop())
    val exu = Module(new EXU.exuTop())
    val gpReg = Module(new WBU.gpReg())
    val pcControl = Module(new WBU.pcControl())
    val memControl = Module(new LSU.memControl())

    ifu.io.pc := pcControl.io.pcOut
    ifu.io.instr := idu.io.instrIn
    idu

}
