package ps2


import chisel3._
import chisel3.util._
import upickle.implicits.key

class ps2Counter extends Module{
    val io = IO( new Bundle {
        val isBreak = Input(Bool()) 
        val keycode = Input(UInt(8.W))
        val count = Output(UInt(8.W))
        }
    )

    val countReg = RegInit(0.U(8.W))
    val keycodeReg = RegNext(io.keycode,0.U(8.W))


    when(keycodeReg =/= io.keycode && ~io.isBreak && keycodeReg === 0.U){ 
        countReg := countReg + 1.U
    }

    io.count := countReg
}