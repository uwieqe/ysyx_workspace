package RV32IM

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
  
  circt.stage.ChiselStage.emitSystemVerilogFile(new cpuTop(), args, firtoolOptions)
}

