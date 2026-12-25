"""DS CodeWarrior runtime symbols identified by calls in verified library functions."""
import re
HELPERS={
    "__rethrow":(0x020b6830,0x020b7454),
    "__unexpected":(0x020b5a2c,0x020b6650),
    "__end__catch":(0x020b5e5c,0x020b6a80),
    "__ptmf_null":(0x020bfc00,0x020c08ec),
    "__cxa_vec_ctor":(0x020b5f70,0x020b6b94),
    "__cxa_vec_cleanup":(0x020b6020,0x020b6c44),
    "__dynamic_cast":(0x020b6384,0x020b6fa8),
    "_s32_div_f":(0x020b3f68,0x020b4b8c),
    "_u32_div_f":(0x020b4174,0x020b4d98),
    "_ll_mod":(0x020b3d40,0x020b4964),
    "_ll_sdiv":(0x020b3d50,0x020b4974),
    "_ll_udiv":(0x020b3f00,0x020b4b24),
    "_ll_ufrom_d":(0x020b243c,0x020b3060),
    "_fflt":(0x020b3894,0x020b44b8),
    "_ffix":(0x020b3860,0x020b4484),
    "_fadd":(0x020b2e10,0x020b3a34),
    "_fsub":(0x020b3ac8,0x020b46ec),
    "_fmul":(0x020b38dc,0x020b4500),
    "_fdiv":(0x020b3424,0x020b4048),
    "_fls":(0x020b33bc,0x020b3fe0),
    "_dadd":(0x020b1fd4,0x020b2bf8),"_dsub":(0x020b2a5c,0x020b3680),
    "_dmul":(0x020b2544,0x020b3168),"_ddiv":(0x020b4370,0x020b4f94),
    "_d2f":(0x020b22ec,0x020b2f10),"_f2d":(0x020b37dc,0x020b4400),
    "_dfix":(0x020b23f0,0x020b3014),"_dflt":(0x020b24c8,0x020b30ec),
    "_dfltu":(0x020b2508,0x020b312c),"_deq":(0x020b32a4,0x020b3ec8),
    "_dgeq":(0x020b3034,0x020b3c58),"_dgr":(0x020b30cc,0x020b3cf0),
    "_dleq":(0x020b3164,0x020b3d88),"_dls":(0x020b3208,0x020b3e2c),
    "memcpy":(0x020a8c44,0x020a9868),
    "memset":(0x020a8cb0,0x020a98d4),
    # C++ names the compiler makes itself, for sources with real classes.
    "__throw":(0x020b67e8,0x020b740c),
    "_Znwm":(0x02002840,0x020028e0),"_Znam":(0x0200285c,0x020028fc),
    "_ZdlPv":(0x02002878,0x02002918),
    "_ZTVSt11logic_error":(0x020c8638,0x020c9348),
    "_ZTVSt12length_error":(0x020c8624,0x020c9334),
    "_ZTVSt12out_of_range":(0x020c8610,0x020c9320),
    "_ZNSt12length_errorD1Ev":(0x020b1f08,0x020b2b2c),
    "_ZNSt12out_of_rangeD1Ev":(0x020b1f40,0x020b2b64),
    "_ZNSt3tr110shared_ptrIcEC1IcNSt6detail14default_deleteIA0_cEEEEPT_T0_":(0x020b1764,0x020b2388),"_ZNSt3tr110shared_ptrIcEC2IcNSt6detail14default_deleteIA0_cEEEEPT_T0_":(0x020b1764,0x020b2388),
}

def runtime_signatures(region):
    specs={"_s32_div_f":("u64","s32, s32"),"_u32_div_f":("u64","u32, u32"),
           "_ll_udiv":("u64","u64, u64"),"_ll_sdiv":("s64","s64, s64"),"_ll_mod":("s64","s64, s64"),
           "_ll_ufrom_d":("u64","f64"),"_d2f":("f32","f64"),"_f2d":("f64","f32"),
           "_dfix":("s32","f64"),"_dflt":("f64","s32"),"_dfltu":("f64","u32")}
    for name in ("_dadd","_dsub","_dmul","_ddiv"):specs[name]="f64","f64, f64"
    out={}
    for name,(ret,params) in specs.items():
        fn=f"func_{HELPERS[name][region=='eur']:08x}"
        out[fn]=f"{ret} {fn}({params});"
    return out

def bind_runtime(name,obj):
    if not obj[1]:return obj
    if name.startswith("_ZTh"):
        from adjusting_destructors import TARGETS,bind
        if name in TARGETS:return bind(name,obj)
    if "_usa_" in name:region=0
    elif "_eur_" in name:region=1
    else:return obj
    def bind(symbol):
        if symbol in HELPERS:return f"target_{HELPERS[symbol][region]:08x}"
        if symbol.startswith("_ZTI13Rtti_"):
            typ=re.fullmatch(r"_ZTI13Rtti_([0-9a-f]{8})",symbol)
            if typ:return "target_"+typ[1]
        node=re.fullmatch(r"_ZN\d+Node_([0-9a-f]{8})_([0-9a-f]{8})(?:_[0-9a-f]+)?([CD])[12]Ev",symbol)
        if node:return "target_"+node[1 if node[3]=="C" else 2]
        if symbol.startswith(("_ZN15Object_","_ZNK15Object_")):
            method=re.fullmatch(r"_ZNK?15Object_[0-9a-f]{8}15method_([0-9a-f]{8})E[A-Za-z0-9_]+",symbol)
            if method:return "target_"+method[1]
        return symbol
    return obj[0],[(off,kind,bind(s),addend) for off,kind,s,addend in obj[1]]
