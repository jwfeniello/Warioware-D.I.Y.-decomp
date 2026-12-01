"""Read CodeWarrior class RTTI and virtual method tables from the retail images."""
import argparse
from collections import defaultdict
import json
import re
import struct
from modules import ROOT,modules

def type_name(raw):
    try:s=raw.decode("ascii")
    except UnicodeDecodeError:return
    if s.startswith("N") and s.endswith("E"):s=s[1:-1]
    names=[]
    while s:
        length=re.match(r"\d{1,3}",s)
        if not length:return
        count=int(length[0]);s=s[length.end():]
        if count>len(s) or not re.fullmatch(r"[A-Za-z_]\w*",s[:count]):return
        names.append(s[:count]);s=s[count:]
    return "::".join(names) if names else None

def index(region):
    parts={p.name:p for p in modules(region)};main=parts["main"]
    types={};vtables={}
    for name,kind in [(b"10IComponent","root"),(b"13CSceneManager","single"),(b"6IScene","multiple")]:
        idx=main.data.index(name+b"\0")
        word=struct.pack("<I",main.base+idx)
        refs=[m.start() for m in re.finditer(re.escape(word),main.data) if m.start()%4==0]
        if len(refs)!=1:raise ValueError((region,name,refs))
        types[struct.unpack_from("<I",main.data,refs[0]-4)[0]]=kind
    common={addr|int(mode=="thumb") for name in ("main","itcm","dtcm") for _,mode,_,addr in parts[name].symbols}
    all_info={}
    for mod,p in parts.items():
        info={}
        for i in range(0,len(p.data)-7,4):
            category,ptr=struct.unpack_from("<II",p.data,i)
            if category not in types:continue
            base=next((m for m in (p,main) if m.base<=ptr<m.base+len(m.data)),None)
            if not base:continue
            pos=ptr-base.base;end=base.data.find(b"\0",pos,pos+256)
            if end<0:continue
            name=type_name(base.data[pos:end])
            if not name:continue
            parents=[]
            if types[category]=="single":
                parents=[(struct.unpack_from("<I",p.data,i+8)[0],2)]
            elif types[category]=="multiple":
                flags,count=struct.unpack_from("<II",p.data,i+8)
                if count>32 or flags&~3 or i+16+8*count>len(p.data):continue
                parents=[struct.unpack_from("<Ii",p.data,i+16+n*8) for n in range(count)]
            info[p.base+i]=dict(name=name,address=p.base+i,bases=[dict(type=base,offset=flags>>8,virtual=bool(flags&1),public=bool(flags&2)) for base,flags in parents])
        all_info[mod]=info
    for mod,p in parts.items():
        info=all_info[mod];visible=all_info["main"]|info
        funcs=common|{a|int(mode=="thumb") for _,mode,_,a in p.symbols}
        tables=[];words=struct.unpack("<"+"I"*(len(p.data)//4),p.data[:len(p.data)//4*4])
        data_ranges=sorted((a,a+size) for _,_,size,a in p.symbols)
        from bisect import bisect_right
        starts=[start for start,_ in data_ranges]
        for i in range(1,len(words)-1):
            typeptr=words[i]
            if typeptr not in visible or words[i+1] not in funcs:continue
            adjust=struct.unpack("<i",struct.pack("<I",words[i-1]))[0]
            if not -0x200000<=adjust<=0:continue
            address=p.base+4*(i+1)
            j=bisect_right(starts,address)-1
            if j>=0 and address<data_ranges[j][1]:continue
            end=i+1
            while end<len(words) and words[end] in funcs:end+=1
            tables.append(dict(address=address,top_offset=adjust,type=typeptr,owner=visible[typeptr]["name"],methods=list(words[i+1:end])))
        for entry in info.values():
            for base in entry["bases"]:
                base["name"]=visible.get(base["type"],{}).get("name")
        vtables[mod]=dict(types=list(info.values()),tables=tables)
    return vtables

if __name__=="__main__":
    p=argparse.ArgumentParser();p.add_argument("region",choices=["usa","eur"]);args=p.parse_args()
    entries=index(args.region);dest=ROOT/"build"/f"classes-{args.region}.json"
    dest.write_text(json.dumps(entries,indent=2))
    classes={t["name"] for m in entries.values() for t in m["types"]};tables=[t for m in entries.values() for t in m["tables"]]
    print(args.region,len(classes),"classes",len(tables),"tables",sum(len(t["methods"]) for t in tables),"method slots")

