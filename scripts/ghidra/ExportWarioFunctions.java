// Export typed C listings for DS program functions selected in a module manifest.
// @category NintendoDS
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.cmd.function.DecompilerParameterIdCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.JumpTable;
import ghidra.program.model.symbol.SourceType;
import java.io.*;
import java.math.BigInteger;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class ExportWarioFunctions extends GhidraScript {
    private final Map<String,StructureDataType> records=new LinkedHashMap<>();

    private DataType type(String name) {
        name=name.trim();
        if (name.endsWith("*"))return new PointerDataType(type(name.substring(0,name.lastIndexOf('*')).trim()),4,currentProgram.getDataTypeManager());
        if (name.startsWith("struct ") && records.containsKey(name.substring(7)))return records.get(name.substring(7));
        return switch (name.trim()) {
            case "void" -> VoidDataType.dataType;
            case "s8" -> SignedCharDataType.dataType;
            case "u8" -> UnsignedCharDataType.dataType;
            case "s16" -> ShortDataType.dataType;
            case "u16" -> UnsignedShortDataType.dataType;
            case "u32" -> UnsignedIntegerDataType.dataType;
            case "s64" -> LongLongDataType.dataType;
            case "u64" -> UnsignedLongLongDataType.dataType;
            case "f32" -> FloatDataType.dataType;
            case "f64" -> DoubleDataType.dataType;
            default -> IntegerDataType.dataType;
        };
    }

    private void readRecords(Path path) throws IOException {
        if (!Files.isRegularFile(path))return;
        List<String[]> fields=new ArrayList<>();
        for (String line:Files.readAllLines(path)) {
            if (line.isBlank())continue;
            String[] p=line.split("\t");
            fields.add(p);
            records.computeIfAbsent(p[0],n->new StructureDataType(n,Integer.parseInt(p[1]),currentProgram.getDataTypeManager()));
        }
        for (String[] p:fields) {
            DataType member=type(p[3]);
            int count=Integer.parseInt(p[5]);
            if (count>1)member=new ArrayDataType(member,count,member.getLength(),currentProgram.getDataTypeManager());
            records.get(p[0]).replaceAtOffset(Integer.parseInt(p[2]),member,member.getLength(),p[4],null);
        }
        println("WWDIY_RECORDS "+records.size()+" structures");
    }

    @Override
    protected void run() throws Exception {
        String[] args=getScriptArgs();
        readRecords(Path.of(args[0]+".records"));
        List<String> manifest=Files.readAllLines(Path.of(args[0]), StandardCharsets.UTF_8);
        Map<Function,Boolean> selected=new LinkedHashMap<>();
        boolean infer=args.length>2 && args[2].equals("infer");
        AddressSet undecided=new AddressSet();
        Map<Address,Function> functions=new LinkedHashMap<>();
        Map<Function,Address> ends=new HashMap<>();
        FunctionManager manager=currentProgram.getFunctionManager();
        var tmode=currentProgram.getRegister("TMode");
        int typed=0;
        for (String line : manifest) {
            String[] p=line.split("\t",-1);
            Address entry=toAddr(Long.parseUnsignedLong(p[0],16));
            Address last=entry.add(Long.parseLong(p[2])-1);
            Function f=manager.getFunctionAt(entry);
            if (f==null) {
                if (currentProgram.getListing().getInstructionAt(entry)==null) {
                    if(tmode!=null) currentProgram.getProgramContext().setValue(tmode,entry,entry,p[1].equals("thumb")?BigInteger.ONE:BigInteger.ZERO);
                    disassemble(entry);
                }
                try {
                    f=manager.createFunction(p[3],entry,new AddressSet(entry,last),SourceType.IMPORTED);
                } catch(Exception ex) {
                    f=createFunction(entry,p[3]);
                }
            }
            if (f==null) continue;
            functions.put(entry,f);
            ends.put(f,last);
            if (infer && p[5].isEmpty())undecided.add(entry);
            if (!f.getName().equals(p[3])) f.setName(p[3],SourceType.IMPORTED);
            if (!p[5].isEmpty()) {
                try {
                    if(args.length>2 && (infer || args[2].equals("stack")))f.setCallingConvention("__stdcall");
                    f.setReturnType(type(p[5]),SourceType.USER_DEFINED);
                    List<Variable> params=new ArrayList<>();
                    boolean varargs=false;
                    for(String param:p[6].split(",")) {
                        if(param.isEmpty() || param.equals("void")) continue;
                        if(param.equals("...")) { varargs=true;break; }
                        params.add(new ParameterImpl("arg"+params.size(),type(param),currentProgram));
                    }
                    f.replaceParameters(params,Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS,true,SourceType.USER_DEFINED);
                    f.setVarArgs(varargs);
                    typed++;
                } catch(Exception ex) {
                    println("Signature skipped at "+entry+" "+ex.getMessage());
                }
            }
            if(p[4].equals("1"))selected.put(f,true);
        }
        Path jumps=Path.of(args[0]+".jumps");
        if (Files.isRegularFile(jumps)) {
            int installed=0;
            for (String line:Files.readAllLines(jumps)) {
                if (line.isBlank())continue;
                String[] parts=line.split(" ");
                Function function=functions.get(toAddr(Long.parseUnsignedLong(parts[0],16)));
                if (function==null)continue;
                Address dispatch=toAddr(Long.parseUnsignedLong(parts[1],16));
                if (!function.getBody().contains(dispatch)) {
                    try {function.setBody(new AddressSet(function.getEntryPoint(),ends.get(function)));}
                    catch(Exception error) {println("Skipped switch at "+dispatch+" "+error.getMessage());continue;}
                }
                int count=Integer.parseInt(parts[2]);
                ArrayList<Address> targets=new ArrayList<>();
                for (int i=0;i<count;i++) {
                    Address slot=dispatch.add(8L+i*4L);
                    if (currentProgram.getListing().getInstructionAt(slot)==null)disassemble(slot);
                    targets.add(slot);
                }
                try {
                    new JumpTable(dispatch,targets,true,0).writeOverride(function);
                    installed++;
                } catch (ghidra.util.exception.InvalidInputException error) {
                    println("Skipped switch at "+dispatch+" "+error.getMessage());
                }
            }
            println("WWDIY_SWITCHES "+installed);
        }
        if(infer) {
            DecompilerParameterIdCmd cmd=new DecompilerParameterIdCmd("Recover call parameters",undecided,SourceType.ANALYSIS,true,true,20);
            cmd.applyTo(currentProgram,monitor);
            try(BufferedWriter out=Files.newBufferedWriter(Path.of(args[0]+".returns"),StandardCharsets.UTF_8)) {
                for(var e:functions.entrySet()){
                    String ty=e.getValue().getReturnType().getDisplayName();
                    out.write(e.getKey().toString(false)+"\t"+ty+"\n");
                }
            }
        }
        DecompInterface decomp=new DecompInterface();
        DecompileOptions opts=new DecompileOptions();
        opts.setMaxPayloadMBytes(40);
        if (args.length>3 && args[3].equals("preserve")) {
            opts.setRespectReadOnly(false);
            opts.setPredicate(false);
            opts.setAnalyzeForLoops(false);
            opts.setSplitStructures(false);
            opts.setSplitArrays(false);
            opts.setSplitPointers(false);
        }
        decomp.setOptions(opts);
        decomp.toggleCCode(true);
        decomp.toggleSyntaxTree(false);
        if(!decomp.openProgram(currentProgram))throw new IOException(decomp.getLastMessage());
        int count=0;
        try(BufferedWriter out=Files.newBufferedWriter(Path.of(args[1]),StandardCharsets.UTF_8)) {
            for(Function f:selected.keySet()) {
                monitor.checkCancelled();
                DecompileResults result=decomp.decompileFunction(f,25,monitor);
                if(!result.decompileCompleted() || result.getDecompiledFunction()==null)continue;
                out.write("// "+f.getEntryPoint().toString(false)+"\n");
                out.write(result.getDecompiledFunction().getC()+"\n");
                count++;
            }
        } finally {decomp.dispose();}
        println("WWDIY_EXPORTED "+count+" / "+selected.size()+" functions, "+typed+" typed signatures");
    }
}
