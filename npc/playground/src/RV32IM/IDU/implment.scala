package RV32IM.IDU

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
  
  val pf = circt.stage.ChiselStage.emitSystemVerilog(new iduTop(), args, firtoolOptions)

  println(pf)
}

