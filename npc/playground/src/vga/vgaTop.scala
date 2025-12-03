package vga

import chisel3._
import chisel3.util._

class top extends Module {
    val io = IO(new Bundle {
        val VGACLK = Output(Bool())
        val hSync = Output(Bool())
        val vSync = Output(Bool())
        val vgaBlankN = Output(Bool())
        val vgaR = Output(UInt(8.W))
        val vgaG = Output(UInt(8.W))
        val vgaB = Output(UInt(8.W))
    })

    val vgaCtrl = Module(new vgaControl())
    val vgaMem = Module(new vmem())

    io.VGACLK := clock.asBool

    vgaMem.io.h_addr := vgaCtrl.io.hAddr
    vgaMem.io.v_addr := vgaCtrl.io.vAddr(8,0)
    vgaCtrl.io.vgaData := vgaMem.io.vga_data

    io.vgaBlankN := vgaCtrl.io.valid
    io.hSync := vgaCtrl.io.hSync
    io.vSync := vgaCtrl.io.vSync
    io.vgaR := vgaCtrl.io.vgaR
    io.vgaG := vgaCtrl.io.vgaG
    io.vgaB := vgaCtrl.io.vgaB
}
