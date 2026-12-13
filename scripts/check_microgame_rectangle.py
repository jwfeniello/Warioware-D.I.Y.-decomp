"""Compare USA object hit tests with retail ARM and a pixel-by-pixel oracle."""

from unicorn import *
from unicorn.arm_const import *
from pathlib import Path
from struct import pack, pack_into
import random
from tempfile import TemporaryDirectory
from modules import ROOT
from verify import compile_c, address_functions, resolve_at
from runtime_calls import bind_runtime
from modules import modules
from src_layout import find, nonmatching

a = 0x1FF9A30
helper = 0x2030FEC
obj = 0x3000000
game = obj + 0x8000
sp = 0x3802000
stop = sp + 0x100
m = next(m for m in modules("usa") if m.name == "itcm")
original = bytes(m.data[a - m.base : a - m.base + 400])
symbol = "itcm_01ff9a30_usa_TestMicrogameObjectInRectangle"
source = find(f"mw_calls_typed_size_{symbol}_arm.cpp")
with TemporaryDirectory() as folder:
    artifact = compile_c(source, "arm", Path(folder) / "rectangle.o", True)
    compiled = resolve_at(bind_runtime(symbol, address_functions(artifact)[symbol]), a)


def machine(code):
    u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    for addr, n in [
        (a & ~4095, 4096),
        (helper & ~4095, 4096),
        (obj, 0x10000),
        (sp - 4096, 8192),
    ]:
        u.mem_map(addr, n)
    u.mem_write(a, code)

    def query(u, addr, size, user):
        if (u.reg_read(UC_ARM_REG_R0), u.reg_read(UC_ARM_REG_R1)) != (game, 3):
            raise RuntimeError("Unexpected object-size lookup arguments")
        u.reg_write(UC_ARM_REG_R0, side // 16 - 1)
        u.reg_write(UC_ARM_REG_PC, u.reg_read(UC_ARM_REG_LR))

    u.hook_add(UC_HOOK_CODE, query, begin=helper, end=helper)
    return u


machines = [machine(code) for code in (original, compiled)]
rng = random.Random(20261204)
hits = 0
for i in range(3600):
    side = (i % 4 + 1) * 16
    bank = i // 4 % 4
    frame = i // 16 % 5
    cx, cy = [rng.randrange(-96, 192) for _ in range(2)]
    ox, oy = cx - side // 2, cy - side // 2
    x1, x2 = sorted(rng.choices(range(ox - 10, ox + side + 10), k=2))
    y1, y2 = sorted(rng.choices(range(oy - 10, oy + side + 10), k=2))
    pts = set(
        (rng.randrange(side), rng.randrange(side))
        for _ in range([0, 1, 2, 4, 16, 64][i // 4 % 6])
    )
    if i % 7 == 0 and pts:
        px, py = sorted(pts)[0]
        x1 = x2 = px + ox
        y1 = y2 = py + oy
    expected = any(x1 <= px + ox <= x2 and y1 <= py + oy <= y2 for px, py in pts)
    hits += expected
    data = bytearray(0x3000)
    pack_into(
        "<ii", data, 8, cx * 4096 + rng.randrange(4096), cy * 4096 + rng.randrange(4096)
    )
    pack_into("<ii", data, 0x50, 3, bank)
    pack_into("<i", data, 0x60, frame)
    for px, py in pts:
        data[0xF0 + bank * 0xA00 + frame * 512 + py * 8 + px // 8] |= 1 << (px % 8)
    for label, u in zip(("retail", "rebuilt"), machines):
        u.mem_write(obj, bytes(data))
        u.mem_write(sp, pack("<ii", x2, y2))
        for reg, val in [
            (UC_ARM_REG_SP, sp),
            (UC_ARM_REG_LR, stop),
            (UC_ARM_REG_R0, obj),
            (UC_ARM_REG_R1, game),
            (UC_ARM_REG_R2, x1),
            (UC_ARM_REG_R3, y1),
        ]:
            u.reg_write(reg, val & 0xFFFFFFFF)
        u.emu_start(a, stop, count=10000)
        if (
            u.reg_read(UC_ARM_REG_PC),
            u.reg_read(UC_ARM_REG_SP),
            u.reg_read(UC_ARM_REG_R0),
        ) != (stop, sp, int(expected)):
            raise RuntimeError(f"Case {i} failed for {label}, expected hit={expected}")
print(
    "3600/3600 original and compiled results agree with pixel intersection;",
    hits,
    "hits",
)
