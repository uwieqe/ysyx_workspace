package RV32IM.IFU

import chisel3._
import chisel3.util._
import chisel3.experimental.ExtModule
import RV32IM.LSU.ExtreadMemlsu

class ExtreadMemifu extends ExtModule with HasExtModuleInline {
    val io = IO(new Bundle {
        val readAddr = Input(UInt(32.W))
        val readData = Output(UInt(32.W))
        val readLen = Input(UInt(3.W))
    })
    
    // 内联 Verilog 代码，调用 DPI-C 函数
    setInline("ExtreadMemifu.v",
        """module ExtreadMemifu(
          |  input [31:0] io_readAddr,
          |  output [31:0] io_readData,
          |  input [2:0] io_readLen
          |);
          |  
          |  import "DPI-C" function int pmem_read_ifu(input int addr, input int len);
          |  
          |  wire [31:0] readLen = {29'b0,io_readLen};
          |  assign io_readData = pmem_read_ifu(io_readAddr, readLen);
          |  
          |endmodule
          |""".stripMargin)
}

class ifu extends Module{
    val io = IO(new Bundle {
        val pc = Input(UInt(32.W))
        val instr = Output(UInt(32.W))
    })
    val imem = Module(new ExtreadMemifu())
    imem.io.readAddr := io.pc
    imem.io.readLen := 4.U
    io.instr := imem.io.readData
}
