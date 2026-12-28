// Create functions Ghidra's auto-analysis missed: VC6 /O2 pads every function to a
// 16-byte boundary with NOPs, so any 16-aligned, non-NOP address in .text that follows
// padding (or a ret) and is not inside a function is a function start.
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;

public class CreateMissingFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        Memory mem = currentProgram.getMemory();
        MemoryBlock text = mem.getBlock(".text");
        FunctionManager fm = currentProgram.getFunctionManager();
        long start = text.getStart().getOffset(), end = text.getEnd().getOffset();
        // stop before the import thunks / library tail
        long limit = Long.parseLong(getScriptArgs()[0], 16);
        int created = 0;
        for (int pass = 0; pass < 3; pass++) {
            for (long a = start; a < Math.min(end, limit); a += 16) {
                Address ad = toAddr(a);
                if (fm.getFunctionContaining(ad) != null) continue;
                byte b = mem.getByte(ad);
                if (b == (byte)0x90 || b == 0) continue;
                byte p = mem.getByte(toAddr(a - 1));
                byte p3 = mem.getByte(toAddr(a - 3));
                if (p != (byte)0x90 && p != (byte)0xc3 && p3 != (byte)0xc2) continue;
                Instruction ins = getInstructionAt(ad);
                if (ins == null) {
                    DisassembleCommand dc = new DisassembleCommand(ad, null, true);
                    dc.applyTo(currentProgram, monitor);
                }
                CreateFunctionCmd cf = new CreateFunctionCmd(ad);
                if (cf.applyTo(currentProgram, monitor)) created++;
            }
        }
        println("created " + created + " functions");
    }
}
