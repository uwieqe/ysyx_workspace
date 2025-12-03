package ps2

import chisel3._
import chisel3.util._

class ps2KeyboardControl extends Module{
    val io = IO( new Bundle {
        val ps2Clk = Input(Bool())
        val ps2Data = Input(Bool())
        val nextdata = Input(Bool())
        val keycode = Output(UInt(8.W))
        val ready = Output(Bool())
        val overflow = Output(Bool())
        }
    )

    val ps2ClkSyncWire = Wire(UInt(3.W))

    // easy fifo
    val fifo = RegInit(VecInit(Seq.fill(16)(0.U(8.W))))
    val rdPtr = RegInit(0.U(4.W))
    val wrPtr = RegInit(0.U(4.W))
    val full = Wire(Bool())
    val empty = Wire(Bool())
    val outData = RegInit(0.U(8.W))

    // store data
    val count = RegInit(0.U(4.W))
    val buffer = RegInit(VecInit(Seq.fill(10)(0.B)))
    

    empty := (rdPtr === wrPtr)
    full := ((wrPtr + 1.U) === rdPtr)
    io.ready := ~empty

    val ps2ClkSync = RegNext(ps2ClkSyncWire(1,0) ## io.ps2Clk,0.U(3.W))
  
    ps2ClkSyncWire := ps2ClkSync
    val samping = Wire(Bool())
    samping := ps2ClkSyncWire(2) & ~ps2ClkSyncWire(1)

    when(io.nextdata && io.ready ){
        rdPtr := rdPtr + 1.U
        outData := fifo(rdPtr)
    }

    when(samping){
        val bufUInt = Cat(buffer.reverse)  // buffer(0) 在最高位
        when(count === 10.U){
            when(io.ps2Data === 1.B && // stop bit
            buffer(0) === 0.B && // start bit
            bufUInt(9,1).xorR === 1.B // odd parity bit
            ){
                when(~full){
                    fifo(wrPtr) := bufUInt(9,1)
                    wrPtr := wrPtr + 1.U
                }
            }
            count := 0.U
        }.otherwise{
            buffer(count) := io.ps2Data
            count := count + 1.U
        }
    }

    io.keycode := outData
    io.overflow := full
}



