package RV32IM.LSU

import chisel3._


object Elaborate extends App {
  val firtoolOptions = Array(
    "--lowering-options=" + List(
      // make yosys happy
      // see https://github.com/llvm/circt/blob/main/docs/VerilogGeneration.md
      "disallowLocalVariables",
      "disallowPackedArrays",
      "locationInfoStyle=none"
    ).reduce(_ + "," + _) 
  )
  
  val pf = circt.stage.ChiselStage.emitSystemVerilog(new memControl(), args, firtoolOptions)

  println(pf)
}

