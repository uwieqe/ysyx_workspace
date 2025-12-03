package vga

import chisel3._
import chisel3.util._


class vgaControl(hFrontporch : Int = 96
                ,hActive : Int = 144
                ,hBackporch : Int = 784
                ,hTotal : Int = 800
                ,vFrontporch : Int = 2
                ,vActive : Int = 35
                ,vBackporch :Int = 515
                ,vTotal : Int = 525
                ) extends Module {
    val io = IO(new Bundle {
        val vgaData = Input(UInt(24.W))
        val hAddr = Output(UInt(10.W))
        val vAddr = Output(UInt(10.W))
        val hSync = Output(Bool())
        val vSync = Output(Bool())
        val valid = Output(Bool())
        val vgaR = Output(UInt(8.W))
        val vgaG = Output(UInt(8.W))
        val vgaB = Output(UInt(8.W))
    })

    val xCnt = RegInit(1.U(10.W))
    val yCnt = RegInit(1.U(10.W))
    
    xCnt := Mux(xCnt === (hTotal).U, 1.U, xCnt + 1.U)
    when(xCnt === (hTotal).U){
        yCnt := Mux(yCnt === (vTotal).U, 1.U, yCnt + 1.U)
    }

    val hVaild = Wire(Bool())
    val vVaild = Wire(Bool())

    io.hSync := (xCnt > (hFrontporch).U)
    io.vSync := (yCnt > (vFrontporch).U)

    hVaild := (xCnt > (hActive).U) && (xCnt <= (hBackporch).U)
    vVaild := (yCnt > (vActive).U) && (yCnt <= (vBackporch).U)

    io.valid := hVaild && vVaild
    io.hAddr := Mux(hVaild, xCnt - (hActive).U - 1.U, 0.U)
    io.vAddr := Mux(vVaild, yCnt - (vActive).U - 1.U, 0.U)

    io.vgaR := Mux(io.valid, io.vgaData(23,16), 0.U)
    io.vgaG := Mux(io.valid, io.vgaData(15,8), 0.U)
    io.vgaB := Mux(io.valid, io.vgaData(7,0), 0.U)
    
}