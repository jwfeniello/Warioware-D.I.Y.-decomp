"""IDA-side export of selected routines after installing cross-module call signatures."""
import json
import os
from pathlib import Path
import ida_auto
import ida_hexrays
import ida_idp
import ida_bytes
import ida_funcs
import ida_ua
import ida_lines
import ida_pro
import idc
import idautils

def export():
    base=Path(os.environ["WWDIY_EXPORT"])
    job=json.loads(base.with_suffix(".json").read_text())
    ida_auto.auto_wait()
    if "bounds" in job:
        for a,length,unit in job.get("pools",[]):
            ida_bytes.del_items(a,ida_bytes.DELIT_SIMPLE,length)
            kind={1:ida_bytes.FF_BYTE,2:ida_bytes.FF_WORD,4:ida_bytes.FF_DWORD}[unit]
            ida_bytes.create_data(a,kind,length,-1)
        fixed=0
        for start,end in job["bounds"]:
            fn=ida_funcs.get_func(start)
            if fn and fn.start_ea==start and fn.end_ea==end:
                continue
            inner=ida_funcs.get_next_func(start)
            while inner and inner.start_ea<end:
                pos=inner.start_ea
                ida_funcs.del_func(pos)
                inner=ida_funcs.get_next_func(pos)
            fn=ida_funcs.get_func(start)
            if fn and fn.start_ea<start:
                ida_funcs.set_func_end(fn.start_ea,start)
            ida_ua.create_insn(start)
            fn=ida_funcs.get_func(start)
            if fn and fn.start_ea==start:
                ok=ida_funcs.set_func_end(start,end)
            else:
                ok=ida_funcs.add_func(start,end)
            fixed+=bool(ok)
        print("Adjusted function ranges",fixed)
    count=0
    if job.get("record_declarations"):
        errors=idc.parse_decls(job["record_declarations"],0)
        if errors:raise RuntimeError(f"IDA rejected the recovered records with {errors} parser errors")
    for a,decl in job["signatures"].items():
        if idc.SetType(int(a),decl):
            count+=1
    ida_auto.auto_wait()
    if job.get("export_names"):
        import re
        symbols={}
        for address,name in idautils.Names():
            if not re.fullmatch(r"[A-Za-z_]\w*",name):continue
            if re.fullmatch(r"(?:sub|func|data|dword|qword|word|byte|off|unk|loc)_(?:ov\d+_)?[0-9a-fA-F]+",name):continue
            flags=ida_bytes.get_full_flags(address)
            fn=ida_funcs.get_func(address)
            if fn and fn.start_ea==address:kind="function"
            elif ida_bytes.is_strlit(flags):kind="string"
            else:kind="data"
            width=next((n for n,test in ((1,ida_bytes.is_byte),(2,ida_bytes.is_word),(4,ida_bytes.is_dword),(8,ida_bytes.is_qword)) if test(flags)),1)
            symbols[name]=[address,kind,width,ida_bytes.get_item_size(address)]
        base.with_suffix(".names.json").write_text(json.dumps(symbols))
    assert ida_hexrays.init_hexrays_plugin()
    print("Applied",count,"signatures")
    with base.with_suffix(".tmp").open("w",encoding="utf8") as out, base.with_suffix(".skip").open("w") as skips:
        for addr in job["export"]:
            try:
                routine=ida_hexrays.decompile(addr)
                text="\n".join(ida_lines.tag_remove(line.line) for line in routine.get_pseudocode())
                out.write(f"// {addr:08x}\n{text}\n\n")
            except Exception as exc:
                skips.write(f"{addr:08x} {exc}\n")
    base.with_suffix(".tmp").replace(base.with_suffix(".c"))
    ida_idp.process_config_directive("ABANDON_DATABASE=YES")

try:
    export()
except Exception:
    import traceback
    traceback.print_exc()
    ida_pro.qexit(1)
ida_pro.qexit(0)
