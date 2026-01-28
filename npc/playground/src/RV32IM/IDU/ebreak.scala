package RV32IM.IDU

import chisel3._
import chisel3.util._
import chisel3.experimental.ExtModule

class ebreak extends ExtModule with HasExtModuleInline {
    val instr = IO(Input(UInt(32.W)))
    
    setInline("ebreak.v",
        """module ebreak(
          |  input [31:0]instr
          |);
          |  
          |  import "DPI-C" function void handle_ebreak();
          |  
          |  always @(*) begin
          |     if (instr == 32'b0000_0000_0001_0000_0000_0000_0111_0011)
          |         handle_ebreak();
          |  end
          |  
          |endmodule
          |""".stripMargin)
}
