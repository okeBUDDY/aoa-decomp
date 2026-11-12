// Decompile functions at the given addresses (hex, comma separated) into an output file.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;

public class Decompile extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        try (PrintWriter w = new PrintWriter(new FileWriter(a[1]))) {
            for (String s : a[0].split(",")) {
                Function f = getFunctionAt(toAddr(Long.parseLong(s, 16)));
                if (f == null) { w.println("// no function at " + s); continue; }
                DecompileResults r = d.decompileFunction(f, 60, monitor);
                w.println("// ---- " + s + " " + f.getName());
                w.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// failed");
            }
        }
    }
}
