"""Read compiler-resolved ABI types from the CodeWarrior DWARF of matched libraries."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from collections import defaultdict
from io import BytesIO
import json
import struct
from elftools.elf.elffile import ELFFile
from modules import ROOT
from sdk_objects import build

def decompile_types(path,names):
    result={}
    with path.open("rb") as stream:
        elf=ELFFile(stream)
        info=elf.get_section_by_name(".debug_info")
        if info is None:return result
        index=elf.get_section_index(".debug_info")
        raw=bytearray(info.data());symbols=elf.get_section_by_name(".symtab")
        for sec in elf.iter_sections():
            if sec["sh_info"]!=index or sec["sh_type"] not in ("SHT_REL","SHT_RELA"):continue
            for rel in sec.iter_relocations():
                symbol=symbols.get_symbol(rel["r_info_sym"])
                if symbol["st_shndx"]==index and rel["r_info_type"]==2:
                    off=rel["r_offset"];adj=rel.entry.get("r_addend",struct.unpack_from("<I",raw,off)[0])
                    struct.pack_into("<I",raw,off,symbol["st_value"]+adj)
        dwarf=elf.get_dwarf_info(relocate_dwarf_sections=False)
        dwarf.debug_info_sec=dwarf.debug_info_sec._replace(stream=BytesIO(raw))
        def datatype(die):
            if "DW_AT_type" not in die.attributes:return "void"
            if not die.attributes["DW_AT_type"].value:return None
            typ=die.get_DIE_from_attribute("DW_AT_type")
            if typ.tag in ("DW_TAG_typedef","DW_TAG_const_type","DW_TAG_volatile_type","DW_TAG_restrict_type"):
                return datatype(typ)
            if typ.tag in ("DW_TAG_reference_type","DW_TAG_pointer_type","DW_TAG_array_type"):
                inner=datatype(typ)
                return (inner or "void")+" *"
            size=typ.attributes.get("DW_AT_byte_size")
            if typ.tag=="DW_TAG_enumeration_type":return "s"+str(8*size.value) if size else "s32"
            if typ.tag!="DW_TAG_base_type" or not size:return None
            encoding=typ.attributes["DW_AT_encoding"].value
            prefix={2:"u",4:"f",5:"s",6:"s",7:"u",8:"u"}.get(encoding)
            if prefix and size.value in (1,2,4,8):return prefix+str(8*size.value)
            return None
        for unit in dwarf.iter_CUs():
            for die in unit.iter_DIEs():
                if die.tag!="DW_TAG_subprogram" or "DW_AT_name" not in die.attributes:continue
                name=die.attributes["DW_AT_name"].value.decode(errors="replace")
                if name not in names:continue
                ret=datatype(die);params=[]
                for child in die.iter_children():
                    if child.tag=="DW_TAG_formal_parameter":params.append(datatype(child))
                    elif child.tag=="DW_TAG_unspecified_parameters":params.append("...")
                if ret and all(params):result[name]=[ret,params]
    return result

def main():
    parser=argparse.ArgumentParser();parser.add_argument("--jobs",type=int,default=3);args=parser.parse_args()
    units=defaultdict(set)
    for index in ("sdk_sources.json","gamespy_sources.json"):
        for record in json.loads((ROOT/"data"/index).read_text()).values():
            units[record["source"],record["mode"],record["version"]].add(record["function"])
    ordering=sorted(units,key=lambda k:(0 if "os_tick.c" in k[0] else 1,-len(units[k])))
    dest=ROOT/"build/sdk-debug-signatures.json";catalog=json.loads(dest.read_text()) if dest.exists() else {}
    def collect(key):
        file,mode,version=key
        missing={name for name in units[key] if file+"#"+name not in catalog}
        if not missing:return {}
        path=build(ROOT/file,mode,version,debug=True)
        if not path:return {}
        return {file+"#"+name:sig for name,sig in decompile_types(path,missing).items()}
    with ThreadPoolExecutor(args.jobs) as pool:
        for i,result in enumerate(pool.map(collect,ordering),1):
            catalog.update(result)
            if i%25==0 or i==len(ordering):
                tmp=dest.with_suffix(".tmp");tmp.write_text(json.dumps(catalog));tmp.replace(dest)
                print(i,"/",len(ordering),len(catalog),"compiled signatures",flush=True)
if __name__=="__main__":main()
