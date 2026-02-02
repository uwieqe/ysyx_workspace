package RV32IM.LSU

import chisel3._
import chisel3.util._
import chisel3.experimental.ExtModule

class ExtreadMemlsu extends ExtModule with HasExtModuleInline {
    val io = IO(new Bundle {
        val readAddr = Input(UInt(32.W))
        val readData = Output(UInt(32.W))
        val readEn = Input(Bool())
        val readLen = Input(UInt(3.W))
    })
    
    // 内联 Verilog 代码，调用 DPI-C 函数
    setInline("ExtreadMemlsu.v",
        """module ExtreadMemlsu(
          |  input [31:0] io_readAddr,
          |  output [31:0] io_readData,
          |  input io_readEn,
          |  input [2:0] io_readLen
          |);
          |  
          |  import "DPI-C" function int pmem_read_lsu(input int addr, input int len);
          |  
          |  wire [31:0] readLen = {29'b0,io_readLen};
          |  assign io_readData = io_readEn ? pmem_read_lsu(io_readAddr, readLen) : 32'b0;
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
        val writeLen = Input(UInt(3.W))
    })
    
    setInline("ExtwriteMem.v",
        """module ExtwriteMem(
          |  input [31:0] io_writeAddr,
          |  input [31:0] io_writeData,
          |  input io_writeEnable,
          |  input [2:0] io_writeLen
          |);
          |  
          |  import "DPI-C" function void pmem_write(input int addr, input int data, input int len);
          |  
          |  wire [31:0]writeLen = {29'b0,io_writeLen};
          |  always @(*) begin
          |     if (io_writeEnable)
          |         pmem_write(io_writeAddr, io_writeData, writeLen);
          |  end
          |  
          |endmodule
          |""".stripMargin)
}

class memControlBundle extends Bundle {
    val memReadAddr = Input(UInt(32.W))
    val memReadData = Output(UInt(32.W))
    val memReadLen = Input(UInt(3.W))
    val memReadEnable = Input(Bool())

    val memWriteAddr = Input(UInt(32.W))
    val memWriteData = Input(UInt(32.W))
    val memWriteLen = Input(UInt(3.W))
    val memWriteEnable = Input(Bool())
}

class memControl extends Module {
    val io = IO(new memControlBundle)

    val readMem = Module(new ExtreadMemlsu())
    val writeMem = Module(new ExtwriteMem())
    
    // read operation
    readMem.io.readAddr := io.memReadAddr
    readMem.io.readLen := 4.U  // 默认读 4 字节
    readMem.io.readEn := io.memReadEnable
    io.memReadData := readMem.io.readData
    
    // write operation
    writeMem.io.writeEnable := io.memWriteEnable
    writeMem.io.writeAddr := io.memWriteAddr
    writeMem.io.writeData := io.memWriteData
    writeMem.io.writeLen := io.memWriteLen
}
