"""Generate matching-oriented C listings from DSD's unified ARM syntax."""
import argparse
import concurrent.futures
import re
import subprocess
import sys
from pathlib import Path
from modules import ROOT

FUNCTION = re.compile(r"^    (?:non_word_aligned_thumb|thumb|arm)_func_start (\S+)\n.*?^    (?:thumb|arm)_func_end \1\s*$", re.M | re.S)

RECORD_FORMS={
    "scoped":["--no-stack-spill","--no-andor","--passes","3"],
    "saved":["--reg-vars","r4,r5,r6,r7,r8,r9,r10,r11","--descending-regs","--no-stack-spill"],
}

def decompile(path):
    listing = path.with_suffix(".c")
    if listing.exists():
        return
    style=path.parent.parent.name
    form=style.rsplit("-",1)[-1]
    if form in RECORD_FORMS:style=style.removesuffix("-"+form)
    style=style.removesuffix("-arrays").removesuffix("-interproc").removesuffix("-members").removesuffix("-classes")
    stackargs=style in ("m2c-stackargs","m2c-arity","m2c-arity-frames","m2c-callsite","m2c-repaired","m2c-verified","m2c-globals","m2c-pointers","m2c-records","m2c-records-globals") or style.startswith("m2c-records-callsite")
    runner=ROOT/("scripts/m2c_stackargs.py" if stackargs else "tools/m2c/m2c.py")
    args = [sys.executable, runner, "-t", "arm-mwcc-c", "--valid-syntax",
            "--comment-style", "none", str(path)]
    if path.with_suffix(".h").exists():
        args.extend(["--context", str(path.with_suffix(".h"))])
    if form in RECORD_FORMS:args.extend(["--no-cache",*RECORD_FORMS[form]])
    if path.parent.parent.name=="m2c-register":
        args.extend(["--reg-vars","r4,r5,r6,r7,r8,r9,r10,r11","--descending-regs"])
    if path.parent.parent.name=="m2c-sdkflow":
        args.extend(["--no-andor","--no-unk-inference"])
    result = subprocess.run(args, capture_output=True)
    if not result.stdout.strip():
        raise RuntimeError(result.stderr.decode(errors="replace")[-500:])
    listing.write_bytes(result.stdout)
    if result.returncode:
        path.with_suffix(".errors").write_bytes(result.stderr)

def generate(region, jobs, context, registers):
    asm = ROOT/"build/ual"/region
    subprocess.run([ROOT/"tools/dsd.exe","dis","--ual","-c",ROOT/"config"/region/"arm9/config.yaml","-a",asm],check=True)
    out = ROOT/"build"/("m2c-register" if registers else "m2c-context" if context else "m2c")/region
    out.mkdir(exist_ok=True,parents=True)
    jobs_list = []
    for path in sorted(asm.glob("*.s")):
        module = path.stem.split("@")[1].rsplit("_",1)[0]
        bodies = [m[0] for m in FUNCTION.finditer(path.read_text())]
        for pos in range(0,len(bodies),40):
            p = out/f"{module}-{pos:05}.s"
            if context and not p.with_suffix(".h").exists():
                raise RuntimeError("Generate contexts with m2c_context.py first")
            if not p.exists():
                p.write_text(".syntax unified\n.text\n"+"\n".join(bodies[pos:pos+40]))
            jobs_list.append(p)
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for i,_ in enumerate(pool.map(decompile,jobs_list),1):
            if i % 25 == 0:
                print(region,i,"/",len(jobs_list),flush=True)

if __name__=="__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("region",choices=["usa","eur"])
    parser.add_argument("--jobs",type=int,default=6)
    parser.add_argument("--context",action="store_true")
    parser.add_argument("--registers",action="store_true")
    args = parser.parse_args()
    generate(args.region,args.jobs,args.context,args.registers)
