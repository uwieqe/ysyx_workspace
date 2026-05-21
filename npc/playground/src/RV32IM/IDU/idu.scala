package RV32IM.IDU


import chisel3._
import chisel3.util._
import chisel3.util.experimental.decode._

import RV32IM.EXU.exCode
import RV32IM.EXU.op1Code
import RV32IM.EXU.op2Code
import RV32IM.EXU.idu2exuControlBundle

import RV32IM.WBU.pcDataType
import RV32IM.WBU.gprDataType
import RV32IM.WBU.memDataType
import RV32IM.WBU.idu2wbuControlBundle

class iduControlBundle extends Bundle{
    val idu2wbuControl = new idu2wbuControlBundle()
    val idu2exuControl = new idu2exuControlBundle()
}
object iduControlBundle {
    def apply(
            ex : exCode.Type = exCode.add
            ,op1 : op1Code.Type = op1Code.rs1
            ,op2 : op2Code.Type = op2Code.rs2
            ,pcDataSel : pcDataType.Type = pcDataType.pc4
            ,gprDataSel : gprDataType.Type = gprDataType.aluResult
            ,rs1Addr : UInt = 0.U(5.W)
            ,rs2Addr : UInt = 0.U(5.W)
            ,rdAddr : UInt = 0.U(5.W)
            ,gprWren : Bool = false.B
            ,gprWrData : UInt = 0.U(32.W)
            ,memDataSel : memDataType.Type = memDataType.none
            ,memWriteEn : Bool = false.B
            ) : iduControlBundle = {
            val bundle = Wire(new iduControlBundle())
            bundle.idu2exuControl.exFunc := ex
            bundle.idu2exuControl.op1Sel := op1
            bundle.idu2exuControl.op2Sel := op2
            bundle.idu2wbuControl.pcDataSel := pcDataSel
            bundle.idu2wbuControl.gprDataSel := gprDataSel
            bundle.idu2wbuControl.gprControl.rs1Address := rs1Addr
            bundle.idu2wbuControl.gprControl.rs2Address := rs2Addr
            bundle.idu2wbuControl.gprControl.rdAddress := rdAddr
            bundle.idu2wbuControl.gprControl.wren := gprWren
            bundle.idu2wbuControl.gprControl.wrData := gprWrData
            bundle.idu2wbuControl.memDataSel := memDataSel
            bundle.idu2wbuControl.memWriteEn := memWriteEn
            bundle
            }
    def dontCare : iduControlBundle = {
        apply()
    }
}




object ImmSel extends ChiselEnum{
  val I, S, B, U, J = Value
}
object Op1Sel extends ChiselEnum{
  val rs1, pc, zero = Value
}
object Op2Sel extends ChiselEnum{
  val rs2, imm, zero = Value
}
object OpfSel extends ChiselEnum{
  val add, mul, dev = Value
}
object WBgprSel extends ChiselEnum{
  val pc4, alu, load = Value
}
object WBpcrSel extends ChiselEnum{
  val pc4, alu = Value
}
object LSMemLen extends ChiselEnum{
  val W, U, B = Value
}
object LSSel extends ChiselEnum{
  val load, store, none= Value
}
class WBBundle extends Bundle{
  val gprSel = WBgprSel()
  val pcSel = WBpcrSel()
  val rd = UInt(5.W)
  val rs1  = UInt(5.W)
  val rs2  = UInt(5.W)
}
class EXBundle extends Bundle{
  val op1Sel = Op1Sel()
  val op2Sel = Op2Sel()
  val opfSel = OpfSel()
}
class LSBundle extends Bundle{
  val lsSel = LSSel()
  val memlen = LSMemLen()
}

case class SelCtrl(
  immType: ImmSel.Type = ImmSel.I,
  op1Sel: Op1Sel.Type = Op1Sel.rs1,
  op2Sel: Op2Sel.Type = Op2Sel.rs2,
  opfSel: OpfSel.Type = OpfSel.add,
  wbGprSel: WBgprSel.Type = WBgprSel.alu,
  wbPcSel: WBpcrSel.Type = WBpcrSel.pc4,
  lsMemLen: LSMemLen.Type = LSMemLen.W,
  lsSel: LSSel.Type = LSSel.none
)
case class InstructionPattern (
    name :String,
    sel : SelCtrl,
    func7:BitPat = BitPat.dontCare(7),
    func3:BitPat = BitPat.dontCare(3),
    opcode:BitPat
  ) extends DecodePattern{
    require(opcode.getWidth == 7, s"opcode width must be 7, got ${opcode.getWidth} for $name")
    require(func7.getWidth == 7, s"func7 width must be 7, got ${func7.getWidth} for $name")
    require(func3.getWidth == 3, s"func3 width must be 3, got ${func3.getWidth} for $name")
    val genPattern = func7 ## BitPat.dontCare(10) ## func3 ## BitPat.dontCare(5) ## opcode;
    def bitPat: BitPat = genPattern;
  }

object Immfield extends DecodeField[InstructionPattern, ImmSel.Type]{
  def name: String = "imm"
  def chiselType: ImmSel.Type = ImmSel()
  def genTable(op: InstructionPattern): BitPat = BitPat(op.sel.immType.litValue.U(ImmSel.getWidth.W))
}


class decodeParser extends Bundle{
    val rd = UInt(5.W)
    val rs1 = UInt(5.W)
    val rs1Sel = Op1Sel()
    val rs2 = UInt(5.W)
    val rs2Sel = Op2Sel()

    val imm = UInt(32.W)
    val immI = UInt(32.W)
    val immS = UInt(32.W)
    val immB = UInt(32.W)
    val immU = UInt(32.W)
    val immJ = UInt(32.W)
    val immSel = ImmSel()
    
    def Parser(instr : UInt) : UInt ={
        rd := instr(11,7)
        rs1 := instr(19,15)
        rs2 := instr(24,20)
        // I-type immediate
        immI := Cat(Fill(20, instr(31)), instr(31,20))
        // S-type immediate
        immS := Cat(Fill(20, instr(31)), instr(31,25), instr(11,7))
        // B-type immediate
        immB := Cat(Fill(19, instr(31)), instr(31), instr(7), instr(30,25), instr(11,8), 0.U(1.W))
        // U-type immediate
        immU := Cat(instr(31,12), Fill(12, 0.U))
        // J-type immediate
        immJ := Cat(Fill(11, instr(31)), instr(31), instr(19,12), instr(20), instr(30,21), 0.U(1.W))
        imm := MuxLookup(immSel ,0.U)(Seq(
            ImmSel.J-> immJ             
            ,ImmSel.I-> immI
            ,ImmSel.B-> immB
            ,ImmSel.S-> immS
            ,ImmSel.U-> immU
            ))
        imm

        
    }
}



class idu extends Module{
    val io = IO(new Bundle {
        val instr = Input(UInt(32.W))
        val iduControl = Flipped(new iduControlBundle())
        val imm = Output(UInt(32.W))
    })

    val decode = Wire(new decodeBundle)
    decode.decodePat(io.instr)

    val enbreakInst = Module(new ebreak())
    enbreakInst.instr := io.instr
    
    val opcode = decode.opcode
    val funct3 = decode.funct3
    val funct7 = decode.funct7
    val rd = decode.rd
    val rs1 = decode.rs1
    val rs2 = decode.rs2
    val imm = decode.imm

    when(opcode === "b1100111".U){
        // JALR
        io.iduControl <> iduControlBundle(
            ex = exCode.add,
            op1 = op1Code.rs1,
            op2 = op2Code.imm,
            pcDataSel = pcDataType.aluResult,
            gprDataSel = gprDataType.pc,
            rs1Addr = rs1,
            rs2Addr = 0.U,
            rdAddr = rd,
            gprWren = true.B,
            gprWrData = 0.U,
            memDataSel = memDataType.none,
            memWriteEn = false.B
        )
    }.elsewhen(opcode === "b0110111".U){
        // LUI
        io.iduControl <> iduControlBundle(
            ex = exCode.add,
            op1 = op1Code.zero,
            op2 = op2Code.imm,
            pcDataSel = pcDataType.pc4,
            gprDataSel = gprDataType.aluResult,
            rs1Addr = 0.U,
            rs2Addr = 0.U,
            rdAddr = rd,
            gprWren = true.B,
            gprWrData = 0.U,
            memDataSel = memDataType.none,
            memWriteEn = false.B
        )
    }.elsewhen(opcode === "b0000011".U){
        // LOAD
        when(funct3 === "b010".U){
            // LW
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.imm,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.memData,
                rs1Addr = rs1,
                rs2Addr = 0.U,
                rdAddr = rd,
                gprWren = true.B,
                gprWrData = 0.U,
                memDataSel = memDataType.word,
                memWriteEn = false.B
            )
        }.elsewhen(funct3 === "b000".U){
            // LB
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.imm,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.memData,
                rs1Addr = rs1,
                rs2Addr = 0.U,
                rdAddr = rd,
                gprWren = true.B,
                gprWrData = 0.U,
                memDataSel = memDataType.byte,
                memWriteEn = false.B
            )

        }.elsewhen(funct3 === "b100".U){
            // LBU
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.imm,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.memData,
                rs1Addr = rs1,
                rs2Addr = 0.U,
                rdAddr = rd,
                gprWren = true.B,
                gprWrData = 0.U,
                memDataSel = memDataType.byteU,
                memWriteEn = false.B
            )

        }.otherwise {
            io.iduControl <> iduControlBundle.dontCare
        }


    }.elsewhen(opcode === "b0100011".U){
        // STORE
        when(funct3 === "b010".U){
            // SW
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.imm,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.none,
                rs1Addr = rs1,
                rs2Addr = rs2,
                rdAddr = 0.U,
                gprWren = false.B,
                gprWrData = 0.U,
                memDataSel = memDataType.word,
                memWriteEn = true.B
            )
        }.elsewhen(funct3 === "b000".U){
            // SB
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.imm,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.none,
                rs1Addr = rs1,
                rs2Addr = rs2,
                rdAddr = 0.U,
                gprWren = false.B,
                gprWrData = 0.U,
                memDataSel = memDataType.byte,
                memWriteEn = true.B
            )
        }.otherwise {
            io.iduControl <> iduControlBundle.dontCare

        }

    }.elsewhen(opcode === "b0010011".U){
        when(funct3 === "b000".U){
            // ADDI
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.imm,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.aluResult,
                rs1Addr = rs1,
                rs2Addr = 0.U,
                rdAddr = rd,
                gprWren = true.B,
                gprWrData = 0.U,
                memDataSel = memDataType.none
            )
        }.otherwise {
            io.iduControl <> iduControlBundle.dontCare
        }
    }.elsewhen(opcode === "b0110011".U){
        when(funct3 === "b000".U && funct7 === "b0000000".U){
            // ADD
            io.iduControl <> iduControlBundle(
                ex = exCode.add,
                op1 = op1Code.rs1,
                op2 = op2Code.rs2,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.aluResult,
                rs1Addr = rs1,
                rs2Addr = rs2,
                rdAddr = rd,
                gprWren = true.B,
                gprWrData = 0.U,
                memDataSel = memDataType.none
            )
        }.elsewhen(funct3 === "b000".U && funct7 === "b0100000".U){
            // SUB
            io.iduControl <> iduControlBundle(
                ex = exCode.sub,
                op1 = op1Code.rs1,
                op2 = op2Code.rs2,
                pcDataSel = pcDataType.pc4,
                gprDataSel = gprDataType.aluResult,
                rs1Addr = rs1,
                rs2Addr = rs2,
                rdAddr = rd,
                gprWren = true.B,
                gprWrData = 0.U,
                memDataSel = memDataType.none
            )
        }.otherwise {
            io.iduControl <> iduControlBundle.dontCare
        }

    }.otherwise {
        io.iduControl <> iduControlBundle.dontCare
    }

        
    io.imm := imm
    
}
