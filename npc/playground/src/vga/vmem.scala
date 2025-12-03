package vga

import chisel3._
import chisel3.util._

class vmem extends BlackBox with HasBlackBoxResource { 
    val io = IO(new Bundle{
        val h_addr = Input(UInt(10.W))
        val v_addr = Input(UInt(9.W))
        val vga_data = Output(UInt(24.W))
    })
    addResource("vga/vmem.v")

}