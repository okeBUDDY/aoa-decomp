// Export every function as: address size name  (to the file given as script arg)
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import java.io.*;

public class ExportFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        String out = getScriptArgs()[0];
        try (PrintWriter w = new PrintWriter(new FileWriter(out))) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                long size = f.getBody().getNumAddresses();
                w.printf("%08x %6x %s%n", f.getEntryPoint().getOffset(), size, f.getName());
            }
        }
    }
}
