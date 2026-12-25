"""Compile source translation units from the four Nintendo DS library reconstructions."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
import subprocess
import sys
import tomllib
from functools import lru_cache
from pathlib import Path
from modules import ROOT

LIBRARIES=("NitroSDK","NitroSystem","NitroWiFi","NitroDWC")
SDKROOT=ROOT/"build/sdk"

@lru_cache(None)
def library_recipe(folder):
    with (folder / "library.toml").open("rb") as stream:
        return tomllib.load(stream)

def published_flags(source):
    component=ROOT/"tools/pokebw2/lib"/source.relative_to(ROOT/"tools/pokebw2/lib").parts[0]
    recipe=library_recipe(component)
    local=source.relative_to(component/"src").as_posix()
    version=recipe.get("file_compilers",{}).get(local,recipe["compiler"])
    flags=recipe["flags"]+recipe.get("file_flags",{}).get(local,[])
    mode="arm"
    for option in flags:
        if option in ("-thumb","-nothumb"):
            mode="thumb" if option=="-thumb" else "arm"
    return version,mode,[arg for flag in flags for arg in flag.split()]
def prepare():
    fx=ROOT/"tools/NitroSDK/gen/nitro/fx"
    header=SDKROOT/"include/nitro/fx/fx_const.h"
    header.parent.mkdir(parents=True,exist_ok=True)
    if not header.exists():
        subprocess.run([sys.executable,fx/"gen_fx_const.py",fx/"fx_const.csv",header],check=True)

def build(source,mode="arm",version="2.0/sp2p4",force=False,debug=False,command_only=False,compile_inputs=False):
    library=source.relative_to(ROOT/"tools").parts[0]
    rel=source.relative_to(ROOT/"tools"/library)
    cw=ROOT/"tools/cw/mwccarm"
    output=(ROOT/"build/sdk-types" if debug else SDKROOT)/version.replace("/","_")/mode/library/rel.with_suffix(".o")
    if output.exists() and not force and not command_only and not compile_inputs:
        return output
    output.parent.mkdir(parents=True,exist_ok=True)
    includes=[ROOT/"scripts/sdk_include",SDKROOT/"include"]+[ROOT/"tools"/lib/"include" for lib in LIBRARIES]
    includes += [ROOT/"tools/NitroDWC/include"/n for n in ("gs","base")]
    component=ROOT/"tools"/library/Path(*rel.parts[:2])/"include"
    if component.is_dir():
        includes.append(component)
    if library=="pokebw2":
        project=ROOT/"tools/pokebw2"
        includes=[project/"include",*sorted((project/"lib").glob("*/include")),ROOT/"scripts/sdk_include"]
    elif library=="GameSpy":
        includes=[ROOT/"scripts/sdk_include/gamespy",ROOT/"tools/GameSpy/src/GameSpy",*includes]
    elif library=="pokediamond":
        project=ROOT/"tools/pokediamond"
        includes=[project/"include",project/"include-mw",
                  *(project/"arm9/lib"/n/"include" for n in ("MSL_C","libnns","NitroSDK"))]
    elif library=="awds":
        includes=[ROOT/"tools/awds/include"]
    elif library=="khdays":
        includes=[ROOT/"tools/khdays/include"]
    elif library=="sonicrush":
        project=ROOT/"tools/sonicrush"
        includes=[project/"lib/include",project/"include",ROOT/"scripts/sdk_include",SDKROOT/"include"]
    tool_version,_,profile=version.partition("+")
    args=[cw/tool_version/"mwccarm.exe","-proc","arm946e","-lang","c99","-enum","int","-O4,p","-gccext,on",
          "-ipa","file","-interworking","-inline","on,noauto","-char","signed","-Cpp_exceptions","off","-nosyspath","-gccinc"]
    args += ["-D"+s for s in ("SDK_CW_FORCE_EXPORT_SUPPORT","SDK_TS","SDK_4M","SDK_ARM9","SDK_CW","SDK_FINALROM",
                              "SDK_CODE_ARM","NNS_FINALROM","_NITRO","NDEBUG")]
    if mode=="thumb":
        args.append("-thumb")
    if library=="pokediamond":
        args.extend(["-DFS_IMPLEMENT","-DDIAMOND","-DENGLISH","-fp","soft"])
    if library=="sonicrush" and source.name in ("os_printf.c","std_string.c"):
        args.extend(["-DWWDIY_STDARG_H","-prefix",ROOT/"tools/pokebw2/include/stdarg.h"])
    if library=="pokebw2" and rel.parts[1]=="dwcutilui":
        args[args.index("signed")]="unsigned"
    if version.startswith("1.2/"):
        i=args.index("-ipa")
        del args[i:i+2]
    if version=="published":
        actual,actual_mode,recipe=published_flags(source)
        if mode!=actual_mode:
            raise ValueError((source,mode,actual_mode))
        args=[cw/actual/"mwccarm.exe",*recipe,"-nosyspath",*(a for a in args if isinstance(a,str) and a.startswith("-D"))]
    elif profile=="awds":
        args=[cw/tool_version/"mwccarm.exe","-O4,p","-proc","arm946e","-interworking","-Cpp_exceptions","off","-nostdinc"]
        if mode=="thumb":args.append("-thumb")
        profile=""
    elif version in ("aletheia","aletheia-layout"):
        from aletheia_profiles import PROJECT,profiles
        actual,actual_mode,recipe=profiles()[source.relative_to(PROJECT).as_posix()]
        if actual.startswith("dsi/dsi/"):
            actual=actual[4:]
        if actual_mode!=mode:
            raise ValueError((source,mode,actual_mode))
        includes=[PROJECT/"src/matched/include",ROOT/"scripts/sdk_include"]
        args=[cw/actual/"mwccarm.exe",*recipe,"-nosyspath","-gccinc"]
        if version=="aletheia-layout":
            source=ROOT/"sdk_layouts/aletheia"/source.relative_to(PROJECT)
    if profile.startswith("gp12"):
        from gamespy_revision import gp_source
        if library!="GameSpy" or source.parent.name!="GP":
            raise ValueError(source)
        includes.insert(0,source.parent)
        profile=profile.removeprefix("gp12").removeprefix("-")
        source=gp_source(source,classic=profile.startswith("classic"))
        profile=profile.removeprefix("classic").removeprefix("-")
    if profile=="pm-plus9":
        from gamespy_revision import stage
        if source != ROOT/"tools/NitroSDK/libraries/spi/src/pm.c":
            raise ValueError(source)
        text=source.read_text()
        start=text.index("void PM_GoSleepMode (")
        end=text.index("\n#define PMi_WAIT_FRAME",start)
        replacement=(ROOT/"sdk_layouts/nitrosdk/pm_sleep.c").read_text()
        includes.insert(0,source.parent)
        source=stage(ROOT/"build/sdk-variants/pm-plus9/pm.c",text[:start]+replacement+text[end:])
        profile=""
    if profile=="wifiui":
        from gamespy_revision import stage
        if library!="pokebw2" or rel.parts[1]!="dwcutilui":raise ValueError(source)
        includes.insert(0,source.parent)
        text=source.read_text()
        if source.name=="keyboard.c":
            text=text.replace("k++, n++)","k++, n++, rect[0] += 0x12)").replace("                rect[0] += 0x12;\n","",1)
            start=text.index("static void touchRelease(void) {")
            fragment=text[start:].replace("    i = 0;\n","",1)
            fragment=fragment.replace("    do {","    i = 0;\n    do {",1)
            text=text[:start]+fragment
        source=stage(ROOT/"build/sdk-variants/wifiui"/source.name,text)
        profile=""
    if profile=="sake9":
        from gamespy_revision import sake_source
        if library!="GameSpy" or source.parent.name!="sake":raise ValueError(source)
        includes.insert(0,source.parent)
        source=sake_source(source)
        profile=""
    if profile.startswith("transport"):
        from gamespy_revision import transport_source
        if library!="GameSpy" or source.parent.name not in ("ghttp","natneg","qr2","gt2","sake"):
            raise ValueError(source)
        includes.insert(0,source.parent)
        profile=profile.removeprefix("transport").removeprefix("-")
        source=transport_source(source,classic=profile.startswith("classic"),retail=profile.startswith("retail"))
        profile=profile.removeprefix("classic").removeprefix("retail").removeprefix("-")
    if profile.startswith("msl"):
        args.extend(["-prefix",ROOT/"tools/pokebw2/include/ctype.h"])
        profile=profile.removeprefix("msl").removeprefix("-")
    if profile.startswith("dwc31"):
        from dwc_revision import dwc_source
        includes.insert(0,source.parent)
        profile=profile.removeprefix("dwc31").removeprefix("-")
        netcheck=profile.startswith("netcheck")
        mslclassic=profile.startswith("mslclassic")
        online=profile.startswith("online")
        source,header_root=dwc_source(source,retail=profile.startswith("retail") or netcheck or mslclassic or online,
                                     netcheck=netcheck,mslclassic=mslclassic,online=online)
        includes.insert(0,header_root)
        profile=profile.removeprefix("retail").removeprefix("-")
        profile=profile.removeprefix("netcheck").removeprefix("-")
        profile=profile.removeprefix("mslclassic").removeprefix("-")
        profile=profile.removeprefix("online").removeprefix("-")
    if profile=="dsmsl":
        from msl_revision import ds_source
        includes.insert(0,source.parent)
        source=ds_source(source)
        profile=""
    if profile=="ds-source":
        includes.insert(0,source.parent)
        source=ROOT/"sdk_layouts/ds-source"/source.relative_to(ROOT/"tools")
        profile=""
    if profile=="variadic" or profile.startswith("variadic-"):
        args.append("-DWWDIY_ARM_VARARGS")
        if library=="NitroSDK" and "dgt" in source.parts:
            args.extend(["-include",ROOT/"tools/NitroSDK/include/nitro/types.h"])
        includes.append(ROOT/"scripts/sdk_include/arm-types")
        profile=profile.removeprefix("variadic").removeprefix("-")
    if profile:
        options={"size":["-O4,s"],"auto":["-inline","auto"],"noipa":["-ipa","function"],
                 "unsigned":["-char","unsigned"],"compact":["-O4,s","-ipa","function","-inline","auto"],
                 "pool":["-constpool"],"sdata0":["-sdatathreshold","0"],
                 "pool0":["-constpool","-sdatathreshold","0"],"poolstrings":["-constpool","-str","pool"]}
        args.extend(options[profile])
    for p in includes:
        args.extend(["-i",p])
    if debug:args.append("-g")
    temp=output.with_name(f"{output.stem}.{os.getpid()}.tmp")
    env=dict(os.environ,LM_LICENSE_FILE=str(cw/"license.dat"))
    if compile_inputs:return args,env,source
    if command_only:return args,env
    proc=subprocess.run([*args,"-c",source,"-o",temp],capture_output=True,env=env)
    if proc.returncode:
        output.with_suffix(".log").write_bytes(proc.stdout+proc.stderr)
        return None
    temp.replace(output)
    return output

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--mode",default="arm",choices=("arm","thumb"))
    parser.add_argument("--version",default="2.0/sp2p4")
    parser.add_argument("--force",action="store_true")
    parser.add_argument("--bw2",action="store_true")
    parser.add_argument("--published",action="store_true",help="use each library's published per-source compiler and flags")
    parser.add_argument("--aletheia",action="store_true",help="compile individual C library sources using their recorded options")
    parser.add_argument("--diamond",action="store_true",help="compile the DS library sources from the Diamond reconstruction")
    parser.add_argument("--khdays",action="store_true",help="compile individual C library functions from the Kingdom Hearts reconstruction")
    parser.add_argument("--sonicrush",action="store_true",help="compile reconstructed library files from Sonic Rush Adventure")
    args=parser.parse_args()
    prepare()
    paths=[p for lib in LIBRARIES for p in (ROOT/"tools"/lib/"libraries").rglob("*.c")
           if not any(s.lower() in ("arm7","wl_arm7","win32") for s in p.parts)]
    if args.bw2:
        paths=[p for lib in ("msl","dwc","dwcutil","dwcutilui","nitrowifi")
               for p in (ROOT/"tools/pokebw2/lib"/lib/"src").rglob("*.c")]
    if args.published:
        paths=sorted((ROOT/"tools/pokebw2/lib").glob("*/src/**/*.c"))
    if args.aletheia:
        from aletheia_profiles import PROJECT,profiles
        units=profiles()
        paths=[PROJECT/p for p in units if (PROJECT/p).is_file()]
    if args.diamond:
        paths=sorted((ROOT/"tools/pokediamond/arm9/lib").glob("*/src/*.c"))
    if args.khdays:
        from sdk_matches import c_definitions
        paths=[p for p in sorted((ROOT/"tools/khdays/libs").rglob("*.c"))
               if "asm_stubs" not in p.parts and c_definitions(p)]
    if args.sonicrush:
        paths=sorted((ROOT/"tools/sonicrush/lib").glob("*/src/**/*.c"))
    with ThreadPoolExecutor(6) as pool:
        if args.aletheia:
            result=list(pool.map(lambda p:build(p,units[p.relative_to(PROJECT).as_posix()][1],"aletheia",args.force),paths))
        elif args.published:
            result=list(pool.map(lambda p:build(p,published_flags(p)[1],"published",args.force),paths))
        else:
            result=list(pool.map(lambda p:build(p,args.mode,args.version,args.force),paths))
    label="published per-source options" if args.published or args.aletheia else f"{args.version} {args.mode}"
    print(label,sum(p is not None for p in result),"of",len(paths),"source files compiled")

if __name__=="__main__":
    main()
