package RV32IM.LSU

import chisel3._
import chisel3.util._
import chisel3.experimental.ExtModule

class ExtreadMem extends ExtModule with HasExtModuleInline {
    val io = IO(new Bundle {
        val readAddr = Input(UInt(32.W))
        val readData = Output(UInt(32.W))
        val readLen = Input(UInt(3.W))
    })
    
    // 内联 Verilog 代码，调用 DPI-C 函数
    setInline("ExtreadMem.v",
        """module ExtreadMem(
          |  input [31:0] readAddr,
          |  output [31:0] readData,
          |  input [2:0] readLen
          |);
          |  
          |  import "DPI-C" function int pmem_read(input int addr, input byte len);
          |  
          |  assign readData = pmem_read(readAddr, readLen);
          |  
          |endmodule
          |""".stripMargin)
}

// 添加写内存的黑盒
class ExtwriteMem extends ExtModule with HasExtModuleInline {
    val io = IO(new Bundle {
        val writeAddr = Input(UInt(32.W))
        val writeData = Input(UInt(32.W))
        val writeEnable = Input(Bool())
        val writeMask = Input(UInt(4.W))
    })
    
    setInline("ExtwriteMem.v",
        """module ExtwriteMem(
          |  input [31:0] writeAddr,
          |  input [31:0] writeData,
          |  inpuy writeEnable,
          |  input [2:0] len
          |);
          |  
          |  import "DPI-C" function void pmem_write(input int addr, input int data, input int len);
          |  
          |  always @(*) begin
          |     if (writeEnable)
          |         pmem_write(writeAddr, writeData, len);
          |  end
          |  
          |endmodule
          |""".stripMargin)
}

class memControl(width: Int = 32) extends Module {
    val io = IO(new Bundle {
        val memReadAddr = Input(UInt(width.W))
        val memReadData = Output(UInt(width.W))
        val memWriteAddr = Input(UInt(width.W))
        val memWriteData = Input(UInt(width.W))
        val memWriteMask = Input(UInt((width/8).W))
        val memReadEnable = Input(Bool())
        val memWriteEnable = Input(Bool())
    })

    val readMem = Module(new ExtreadMem())
    val writeMem = Module(new ExtwriteMem())
    
    // read operation
    readMem.io.readAddr := io.memReadAddr
    readMem.io.readLen := 4.U  // 默认读 4 字节
    io.memReadData := Mux(io.memReadEnable, readMem.io.readData, 0.U)
    
    // write operation
    writeMem.io.writeEnable := io.memWriteEnable
    writeMem.io.writeAddr := io.memWriteAddr
    writeMem.io.writeData := io.memWriteData
    writeMem.io.writeMask := io.memWriteMask
}
