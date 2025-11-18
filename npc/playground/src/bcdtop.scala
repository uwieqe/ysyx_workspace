package top_bcd

import bcd._
import encoder._

import chisel3._
import chisel3.util._

class top extends Module {
    val io = IO( new Bundle {
        val sw = Input(UInt(8.W))
        val led = Output(UInt(4.W))
        val seg_high = Output(UInt(8.W))
        }
    )

    val encoder = Module(new encoder823())
    val bcd2seg_high = Module(new bcd2seg())

    encoder.io.sel := io.sw
    encoder.io.en := true.B
    io.led := Cat(encoder.io.valid, encoder.io.out)
    bcd2seg_high.io.bcd := encoder.io.out
    io.seg_high := ~bcd2seg_high.io.seg
}