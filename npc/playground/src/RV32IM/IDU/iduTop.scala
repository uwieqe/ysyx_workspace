package RV32IM.IDU


import chisel3._
import chisel3.util._

object exCode extends ChiselEnum{
    val add ,sub ,mult ,divide = Value
}

object op1Code extends ChiselEnum{
    val rs1 ,pc = Value
}
object op2Code extends ChiselEnum{
    val rs2 ,imm = Value
}
object wbCode extends ChiselEnum{
    val alu ,mem ,pc4 = Value
}

class decodeBundle extends Bundle{
    val opcode = UInt(7.W)
    val rd = UInt(5.W)
    val rs1 = UInt(5.W)
    val rs2 = UInt(5.W)
    val funct3 = UInt(3.W)
    val funct7 = UInt(7.W)
    val imm = UInt(32.W)
    val immI = UInt(32.W)
    val immS = UInt(32.W)
    val immB = UInt(32.W)
    val immU = UInt(32.W)
    val immJ = UInt(32.W)
    val isJump = Bool()
    val isBranch = Bool()
    val isLoad = Bool()
    val loadLen = UInt(3.W)
    val isStore = Bool()
    val storeLen = UInt(3.W)
    val isALUImm = Bool()
    val ecCode = exCode()
    def decodePat(instr : UInt) : decodeBundle ={
        opcode := instr(6,0)
        rd := instr(11,7)
        funct3 := instr(14,12)
        rs1 := instr(19,15)
        rs2 := instr(24,20)
        funct7 := instr(31,25)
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
        imm := MuxLookup(opcode ,0.U)(Seq(
             "b1100111".U -> immI // JALR
            ,"b1101111".U -> immJ // JAL
            ,"b0010011".U -> immI // OP-IMM
            ,"b0000011".U -> immI // LOAD
            ,"b0100011".U -> immS // STORE
            ))
        isJump := MuxLookup(opcode ,false.B)(Seq(
             "b1100111".U -> true.B // JALR
            ,"b1101111".U -> true.B // JAL
            ))
        this
    }
}



class iduTop extends Module{
    val io = IO(new Bundle {
        val instr = Input(UInt(32.W))
        val imm = Output(UInt(32.W))
        val rs1 = Output(UInt(5.W))
        val rs2 = Output(UInt(5.W))
        val rd = Output(UInt(5.W))
        val isJump = Output(Bool())
        val exFunc = Output(exCode())
    })

    val decode = Wire(new decodeBundle)
    decode.decodePat(io.instr)

    io.rs1 := decode.rs1
    io.rs2 := decode.rs2
    io.rd := decode.rd
    io.imm := MuxLookup(decode.opcode ,0.U)(Seq(
        "b1100111".U -> decode.immI // JALR
        ,"b0010011".U -> decode.immI // OP-IMM
        )
    )
    io.isJump := MuxLookup(decode.opcode ,false.B)(Seq(
        "b1100111".U -> true.B // JALR
        ,"b1101111".U -> true.B // JAL
        )
    )
    io.exFunc := MuxLookup(decode.opcode ,exCode.add)(Seq(
        "b1100111".U -> exCode.add // JALR
        ,"b0010011".U -> MuxLookup(decode.funct3 ,exCode.add)(Seq( // OP-IMM
            "b000".U -> exCode.add // ADDI
        ))
    ))
    
    
}
