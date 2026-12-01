"""Recover implicit C++ construction of fixed-size game object arrays."""
from collections import defaultdict
from pathlib import Path
import re
from modules import ROOT
from verify import address_functions,compile_c,resolve_at
from runtime_calls import bind_runtime

ARRAY=re.compile(r"(?m)^(\s*)(target_([0-9a-f]{8})(?:_a[45])?)\(([^,\n]+),\s*(0x[0-9a-f]+|\d+),\s*(0x[0-9a-f]+|\d+),\s*(target_([0-9a-f]{8}))(?:,\s*(target_([0-9a-f]{8})))?\);")
CALL=re.compile(r"\b(target_[0-9a-f]{8}(?:_a\d+)?)\s*\(")
SYMBOL=re.compile(r"\b(target_[0-9a-f]{8}(?:_a\d+)?)\b")
RUNTIMES={"usa":("020b5f70","020b6020"),"eur":("020b6b94","020b6c44")}
TYPES="""typedef unsigned int u32;
typedef int s32;
typedef unsigned char undefined, undefined1, u8, uchar, byte;
typedef unsigned short undefined2, u16, ushort;
typedef unsigned int undefined4, uint;
typedef long long s64;
typedef unsigned long long u64, undefined8;
inline void* operator new(unsigned long,void* at){ return at; }
template<class T, unsigned N> struct MemberArray { T element[N]; };
"""

def convert(body,region,as_members=False):
    ctor,destructor=RUNTIMES[region]
    types={}
    def repl(m):
        pad,_,helper,obj,count,size,_,func,_,dtor=m.groups()
        if helper not in (ctor,destructor):return m[0]
        if helper==ctor and not dtor:return m[0]
        if helper==destructor and dtor:return m[0]
        if helper==destructor:func,dtor="00000000",func
        if "(void *)" in obj:obj=obj.replace("(void *)","")
        label=f"Node_{func}_{dtor}"
        types[label]=(func,dtor,int(size,0))
        array=f"MemberArray<{label},{count}>"
        return (f"{pad}new ((void *)({obj})) {array};" if helper==ctor else
                f"{pad}(({array} *)({obj}))->~MemberArray();")
    body=ARRAY.sub(repl,body)
    if not types:return
    prefix=[TYPES]
    for label,(ctor,dtor,size) in types.items():
        prefix.append(f"struct {label} {{ unsigned char storage[{size}]; {label}(); ~{label}(); }};")
        if as_members:
            pat=r"(?m)^(\s*)target_"+ctor+r"(?:_a1)?\(([^;\n]+)\);$"
            body=re.sub(pat,lambda m:f"{m[1]}new ((void *)({m[2]})) {label};",body)
            pat=r"(?m)^(\s*)target_"+dtor+r"(?:_a1)?\(([^;\n]+)\);$"
            body=re.sub(pat,lambda m:f"{m[1]}(({label} *)({m[2]}))->~{label}();",body)
    called=set(CALL.findall(body))
    for sym in sorted(set(SYMBOL.findall(body))):
        prefix.append('extern "C" '+("int "+sym+"(...);" if sym in called else "unsigned char "+sym+"[];"))
    return "\n".join(prefix)+'\nextern "C" '+body+"\n"

def owner_body(body,region):
    """Place arrays and scalar members in the observed order and byte layout."""
    ctor,_=RUNTIMES[region]
    lines=body.splitlines()
    linear=re.compile(r"^\s*target_([0-9a-f]{8})(?:_a1)?\(arg0 \+ (0x[0-9a-f]+|\d+)\);$")
    entries=[]
    for i,line in enumerate(lines):
        arr=ARRAY.fullmatch(line)
        scalar=linear.fullmatch(line)
        if arr and arr[3]==ctor and arr[10]:
            loc=re.fullmatch(r"arg0 \+ (0x[0-9a-f]+|\d+)",arr[4])
            if loc:entries.append((i,int(loc[1],0),arr[8],arr[10],int(arr[6],0),int(arr[5],0),True))
        elif scalar:
            entries.append((i,int(scalar[2],0),scalar[1],None,None,1,False))
    bands=[]
    for item in entries:
        if not bands or item[0]!=bands[-1][-1][0]+1 or item[1]<=bands[-1][-1][1]:bands.append([])
        bands[-1].append(item)
    if not bands:return
    band=max(bands,key=len)
    if len(band)<2 or not any(e[-1] for e in band):return
    opening=next(i for i,line in enumerate(lines) if line.strip()=="{")
    before="\n".join(lines[opening+1:band[0][0]])
    after="\n".join(lines[band[-1][0]+1:-1])
    locals_=re.findall(r"(?m)^  (?:int|uint|undefined\d*|char|byte|ushort)\s+\**\w+;",before)
    for v in locals_:before=before.replace(v,"")
    after="\n".join(locals_)+"\n"+after.replace("return arg0;","return;")
    prefix=[TYPES]
    rest=before+"\n"+after
    called=set(CALL.findall(rest))
    for sym in sorted(set(SYMBOL.findall(rest))):
        prefix.append('extern "C" '+("int "+sym+"(...);" if sym in called else "unsigned char "+sym+"[];"))
    types={};fields=[];cursor=0
    known={func:(dtor,size) for _,_,func,dtor,size,_,is_array in band if is_array}
    openingSize=band[0][1]
    prefix.append(f"struct Header {{ unsigned char initial[{openingSize}]; inline Header() {{ unsigned char *arg0=(unsigned char *)this;\n"+before+"\n} };")
    fields.append("Header header;");cursor=openingSize
    for j,(_,off,func,dtor,size,n,array) in enumerate(band):
        if not size:
            dtor,size=known.get(func,(None,None))
            if not size:size=band[j+1][1]-off if j+1<len(band) else 1
        if off<cursor:return
        if off>cursor:fields.append(f"unsigned char gap_{cursor:x}[{off-cursor}];")
        label=f"Node_{func}_{dtor or '00000000'}"
        if label in types and types[label]!=size:label+=f"_{size:x}"
        if label not in types:
            methods=f"{label}();"+(f" ~{label}();" if dtor else "")
            prefix.append(f"struct {label} {{ unsigned char storage[{size}]; {methods} }};")
            types[label]=size
        fields.append(f"{label} member_{off:x}"+(f"[{n}]" if array else "")+";")
        cursor=off+n*size
    label="SceneOwner"
    prefix.append(f"struct {label} {{\n"+"\n".join("    "+f for f in fields)+f"\n    {label}();\n}};")
    prefix.append(f"{label}::{label}() {{ unsigned char *arg0=(unsigned char *)this;\n"+after+"\n}")
    return "\n".join(prefix)+"\n"

def method_body(body,kind):
    signature,separator,statements=body.partition("{")
    header=re.fullmatch(r"(\S[^\n]*?)\s*(\w+_(?:usa|eur)_\w+)\s*\(([^()\n]*)\)\s*",signature.strip())
    if not separator or not header:return
    params=header[3].split(",")
    first=re.fullmatch(r"(.*?)\s*\barg0",params[0].strip())
    if not first or not first[1].strip():return
    if any("arg" not in p for p in params[1:]):return
    if not re.search(r"\breturn\s+arg0\s*;",statements):return
    if re.search(r"\breturn (?!arg0\s*;)",statements):return
    itype=first[1].strip();label="SceneOwner";args=",".join(params[1:])
    if kind=="destroy" and args:return
    name=label if kind=="construct" else "~"+label
    statements=re.sub(r"\breturn\s+arg0\s*;","return;",statements)
    called=set(CALL.findall(statements))
    pre=[TYPES]
    for sym in sorted(set(SYMBOL.findall(statements))):
        pre.append('extern "C" '+("int "+sym+"(...);" if sym in called else "unsigned char "+sym+"[];"))
    pre.append(f"struct {label} {{ {name}({args}); }};")
    pre.append(f"{label}::{name}({args}) {{ {itype} arg0=({itype})this;"+statements)
    return "\n".join(pre)+"\n"

def probe():
    from compare_candidate import best_source
    from modules import modules
    from difflib import SequenceMatcher
    from capstone import Cs,CS_ARCH_ARM,CS_MODE_ARM
    for mod,addr in [("ov012",0x21de4e0),("ov020",0x21deef0)]:
        seed,_=best_source("usa",mod,addr);row=seed["row"];m=next(m for m in modules("usa") if m.name==mod)
        raw=m.data[addr-m.base:addr-m.base+row[5]];d=Cs(CS_ARCH_ARM,CS_MODE_ARM)
        for members in (False,True):
            text=convert(seed["body"],"usa",members)
            if not text:continue
            folder=ROOT/"build/cxx-class-inits";folder.mkdir(exist_ok=True)
            f=folder/("mw_calls_typed_"+("size_" if seed["compact"] else "")+row[-1]+"_arm.cpp");f.write_text(text)
            try:o=compile_c(f,"arm",f.with_suffix(".o"),True)
            except Exception as e:print(e.stdout.decode(errors="replace")[:1400]);continue
            obj=address_functions(o)[row[-1]];rel=[]
            for i,t,s,add in obj[1]:
                if s=="__cxa_vec_ctor":s="target_020b5f70"
                if s=="__cxa_vec_cleanup":s="target_020b6020"
                method=re.match(r"_ZN\d+Node_([0-9a-f]{8})_([0-9a-f]{8})([DC])[12]Ev$",s)
                if method:s="target_"+method[2 if method[3]=="D" else 1]
                rel.append((i,t,s,add))
            a=resolve_at((obj[0],rel),addr)
            if a:
                words=lambda b:[b[i:i+4] for i in range(0,len(b),4)]
                diff=SequenceMatcher(None,words(a),words(raw),autojunk=False);print(mod,len(a),len(raw),members,diff.ratio(),sum(x!=y for x,y in zip(words(a),words(raw))),flush=True)
            else:print(set(s for _,_,s,_ in rel if not s.startswith("target_")))
if __name__=="__main__":probe()
