// A small ARMv5TE interpreter for the few routines that have no native
// source: hand-written assembly, functions not yet decompiled, and anything
// that failed to compile natively. It runs the retail ARM code in place
// (DS addresses are real addresses in this process) and calls out to native
// code whenever it branches to a function that has one.
#include <string.h>
#include <stdlib.h>
#include "ds.h"

#define SENTINEL 0xfffffff0u
volatile u32 arm_current_pc;

typedef struct {
    u32 r[16];
    int n, z, c, v, t;
} Arm;

void bios_swi(int number, u32 *r);  // hle.c

static u32 rd32(u32 a) {
    if (port_is_code(a)) return port_pristine32(a & ~3u);
    return DS32(a & ~3u);
}
static u16 rd16(u32 a) {
    if (port_is_code(a)) return (u16)(port_pristine32(a & ~3u) >> ((a & 2) * 8));
    return DS16(a & ~1u);
}
static u8 rd8(u32 a) {
    if (port_is_code(a)) return (u8)(port_pristine32(a & ~3u) >> ((a & 3) * 8));
    return DS8(a);
}

static int cond_ok(Arm *s, u32 cond) {
    switch (cond) {
    case 0: return s->z;
    case 1: return !s->z;
    case 2: return s->c;
    case 3: return !s->c;
    case 4: return s->n;
    case 5: return !s->n;
    case 6: return s->v;
    case 7: return !s->v;
    case 8: return s->c && !s->z;
    case 9: return !s->c || s->z;
    case 10: return s->n == s->v;
    case 11: return s->n != s->v;
    case 12: return !s->z && s->n == s->v;
    case 13: return s->z || s->n != s->v;
    default: return 1;
    }
}

static u32 cpsr_of(Arm *s) {
    return (u32)s->n << 31 | (u32)s->z << 30 | (u32)s->c << 29 | (u32)s->v << 28 | (os_cpsr & 0xff) | (u32)s->t << 5;
}

typedef u64 (*NativeFn)(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

static void call_native(Arm *s, void *fn) {
    u32 *sp = (u32 *)(uintptr_t)s->r[13];
    u64 r = ((NativeFn)fn)(s->r[0], s->r[1], s->r[2], s->r[3], sp[0], sp[1], sp[2], sp[3], sp[4], sp[5], sp[6], sp[7]);
    s->r[0] = (u32)r;
    s->r[1] = (u32)(r >> 32);
}

// Decide where execution goes after a branch to `target`. Returns 1 if the
// interpreter keeps running ARM code there, 0 if it called native code (and
// set pc to the return address) - or the sentinel, to stop.
// Call histogram (WWDIY_CALLTRACE=<first>-<last frame>): every branch from
// interpreted code to a function start is counted while it is on.
int arm_calltrace_on;
static struct { u32 addr, n; } calls[1 << 14];
static void count_call(u32 addr) {
    u32 h = (addr >> 2) * 2654435761u >> 18;
    for (;; h = (h + 1) & ((1 << 14) - 1)) {
        if (calls[h].addr == addr) { ++calls[h].n; return; }
        if (!calls[h].addr) { calls[h].addr = addr; calls[h].n = 1; return; }
    }
}
static int by_count(const void *a, const void *b) {
    u32 x = ((const u32 *)a)[1], y = ((const u32 *)b)[1];
    return x < y ? 1 : x > y ? -1 : 0;
}
void arm_calltrace_dump(void) {
    qsort(calls, 1 << 14, sizeof calls[0], by_count);
    for (int i = 0; i < (1 << 14) && calls[i].n; ++i) {
        const PortFunc *f = port_find(calls[i].addr);
        port_log("calls %8u %08x %s", calls[i].n, calls[i].addr, f && f->name ? f->name : "?");
    }
    memset(calls, 0, sizeof calls);
}

static void branch(Arm *s, u32 target, int link) {
    if (target == SENTINEL || target == (SENTINEL | 1)) {
        s->r[15] = SENTINEL;
        return;
    }
    {
        static u32 cw = 1, last;
        if (cw == 1) { const char *w = getenv("WWDIY_CHANGE"); cw = w ? (u32)strtoul(w, 0, 16) : 0; if (cw) last = DS32(cw); }
        if (cw && DS32(cw) != last) {
            port_log("change %08x: %08x -> %08x before branch %08x from pc %08x lr %08x", cw, last, DS32(cw), target, s->r[15], s->r[14]);
            last = DS32(cw);
        }
    }
    const PortFunc *f = port_find(target & ~1u);
    if (arm_calltrace_on && f && (link || s->r[14] == s->r[15] + 4 || 1)) {
        if (link) count_call(target & ~1u);
        static u32 watch = 1;
        if (watch == 1) { const char *w = getenv("WWDIY_ARGTRACE"); watch = w ? (u32)strtoul(w, 0, 16) : 0; }
        if (watch == (target & ~1u)) {
            const u32 *sp = (const u32 *)DSPTR(s->r[13]);
            port_log("args %08x: %08x %08x %08x %08x | %08x %08x %08x lr %08x", watch, s->r[0], s->r[1], s->r[2], s->r[3], sp[0], sp[1], sp[2], s->r[14]);
        }
    }
    int port_is_interp(const PortFunc *f);
    int interp_here = f ? port_is_interp(f) : (port_containing(target & ~1u) != 0);
    if (interp_here) {
        s->t = target & 1;
        s->r[15] = target & ~1u;
        return;
    }
    // Native code (a decompiled function, an HLE routine, or a host pointer).
    void *fn = port_native(target);
    if (!fn) port_fatal("interpreter: branch to %08x with no code", target);
    u32 ret = link ? s->r[14] : s->r[14];
    call_native(s, fn);
    s->t = ret & 1;
    s->r[15] = ret & ~1u;
    if (ret == SENTINEL || ret == (SENTINEL | 1)) s->r[15] = SENTINEL;
}

static u32 shift_value(Arm *s, u32 value, u32 type, u32 amount, int *carry, int imm_form) {
    *carry = s->c;
    switch (type) {
    case 0:  // LSL
        if (amount == 0) return value;
        if (amount < 32) { *carry = value >> (32 - amount) & 1; return value << amount; }
        *carry = amount == 32 ? value & 1 : 0;
        return 0;
    case 1:  // LSR
        if (imm_form && amount == 0) amount = 32;
        if (amount == 0) return value;
        if (amount < 32) { *carry = value >> (amount - 1) & 1; return value >> amount; }
        *carry = amount == 32 ? value >> 31 : 0;
        return 0;
    case 2:  // ASR
        if (imm_form && amount == 0) amount = 32;
        if (amount == 0) return value;
        if (amount < 32) { *carry = (s32)value >> (amount - 1) & 1; return (u32)((s32)value >> amount); }
        *carry = value >> 31;
        return (u32)((s32)value >> 31);
    default:  // ROR / RRX
        if (imm_form && amount == 0) {
            *carry = value & 1;
            return (u32)s->c << 31 | value >> 1;
        }
        if (amount == 0) return value;
        amount &= 31;
        if (amount == 0) { *carry = value >> 31; return value; }
        *carry = value >> (amount - 1) & 1;
        return value >> amount | value << (32 - amount);
    }
}

static u32 reg(Arm *s, int n) { return n == 15 ? s->r[15] + 8 : s->r[n]; }

static void set_pc(Arm *s, u32 value, int link) {
    branch(s, value, link);
}

static void data_processing(Arm *s, u32 op) {
    int carry = s->c;
    u32 op2;
    if (op & (1u << 25)) {
        u32 rot = (op >> 8 & 15) * 2, imm = op & 255;
        op2 = rot ? imm >> rot | imm << (32 - rot) : imm;
        if (rot) carry = op2 >> 31;
    } else {
        u32 rm = reg(s, op & 15);
        u32 type = op >> 5 & 3;
        if (op & 16) {
            u32 amount = s->r[op >> 8 & 15] & 255;
            if ((op & 15) == 15) rm += 4;
            op2 = shift_value(s, rm, type, amount, &carry, 0);
        } else {
            op2 = shift_value(s, rm, type, op >> 7 & 31, &carry, 1);
        }
    }
    u32 opcode = op >> 21 & 15, S = op >> 20 & 1, rd = op >> 12 & 15;
    u32 rn = reg(s, op >> 16 & 15);
    if (!(op & (1u << 25)) && (op & 16) && (op >> 16 & 15) == 15) rn += 4;
    u64 wide;
    u32 res = 0;
    int write = 1, logical = 0;
    int c = s->c, v = s->v;
    switch (opcode) {
    case 0: res = rn & op2; logical = 1; break;
    case 1: res = rn ^ op2; logical = 1; break;
    case 2: res = rn - op2; c = rn >= op2; v = ((rn ^ op2) & (rn ^ res)) >> 31; break;
    case 3: res = op2 - rn; c = op2 >= rn; v = ((op2 ^ rn) & (op2 ^ res)) >> 31; break;
    case 4: wide = (u64)rn + op2; res = (u32)wide; c = wide >> 32; v = (~(rn ^ op2) & (rn ^ res)) >> 31; break;
    case 5: wide = (u64)rn + op2 + s->c; res = (u32)wide; c = wide >> 32; v = (~(rn ^ op2) & (rn ^ res)) >> 31; break;
    case 6: wide = (u64)rn - op2 - !s->c; res = (u32)wide; c = !(wide >> 63) && (u64)rn >= (u64)op2 + !s->c; v = ((rn ^ op2) & (rn ^ res)) >> 31; break;
    case 7: wide = (u64)op2 - rn - !s->c; res = (u32)wide; c = (u64)op2 >= (u64)rn + !s->c; v = ((op2 ^ rn) & (op2 ^ res)) >> 31; break;
    case 8: res = rn & op2; logical = 1; write = 0; break;
    case 9: res = rn ^ op2; logical = 1; write = 0; break;
    case 10: res = rn - op2; c = rn >= op2; v = ((rn ^ op2) & (rn ^ res)) >> 31; write = 0; break;
    case 11: wide = (u64)rn + op2; res = (u32)wide; c = wide >> 32; v = (~(rn ^ op2) & (rn ^ res)) >> 31; write = 0; break;
    case 12: res = rn | op2; logical = 1; break;
    case 13: res = op2; logical = 1; break;
    case 14: res = rn & ~op2; logical = 1; break;
    case 15: res = ~op2; logical = 1; break;
    }
    if (S && rd != 15) {
        s->n = res >> 31;
        s->z = res == 0;
        if (logical) s->c = carry;
        else { s->c = c; s->v = v; }
    }
    if (write) {
        if (rd == 15) set_pc(s, res, 0);
        else s->r[rd] = res;
    }
}

static void exec_arm(Arm *s, u32 op) {
    u32 pc = s->r[15];
    s->r[15] = pc + 4;  // default next; reads of r15 use reg() = pc+8
#define NEXT_PC_UNCHANGED (s->r[15] == pc + 4)
    if ((op >> 28) == 15) {
        if ((op & 0x0e000000) == 0x0a000000) {  // BLX imm
            s32 off = (s32)(op << 8) >> 6;
            u32 target = pc + 8 + off + ((op >> 23) & 2);
            s->r[14] = pc + 4;
            set_pc(s, target | 1, 1);
            return;
        }
        if ((op & 0x0d70f000) == 0x0550f000) return;  // PLD
        port_fatal("interpreter: unknown unconditional op %08x at %08x", op, pc);
    }
    s->r[15] = pc;
    if (!cond_ok(s, op >> 28)) { s->r[15] = pc + 4; return; }
    // Temporarily keep r15 = pc so reg() yields pc + 8.
    u32 bits = op >> 25 & 7;
    u32 next = pc + 4;
#define DONE(x) do { x; if (s->r[15] == pc) s->r[15] = next; return; } while (0)
    if ((op & 0x0ffffff0) == 0x012fff10) {  // BX
        set_pc(s, s->r[op & 15], 0);
        return;
    }
    if ((op & 0x0ffffff0) == 0x012fff30) {  // BLX reg
        u32 t = s->r[op & 15];
        s->r[14] = next;
        set_pc(s, t, 1);
        return;
    }
    if ((op & 0x0fff0ff0) == 0x016f0f10) {  // CLZ
        u32 v = s->r[op & 15];
        DONE(s->r[op >> 12 & 15] = v ? __builtin_clz(v) : 32);
    }
    if (bits == 0 && (op & 0x90) == 0x90 && (op & 0x60) == 0) {
        if ((op & 0x0fc000f0) == 0x00000090) {  // MUL / MLA
            u32 rd = op >> 16 & 15, res = s->r[op & 15] * s->r[op >> 8 & 15];
            if (op & (1 << 21)) res += s->r[op >> 12 & 15];
            s->r[rd] = res;
            if (op & (1 << 20)) { s->n = res >> 31; s->z = res == 0; }
            DONE((void)0);
        }
        if ((op & 0x0f8000f0) == 0x00800090) {  // UMULL/UMLAL/SMULL/SMLAL
            u32 lo = op >> 12 & 15, hi = op >> 16 & 15;
            u64 res;
            if (op & (1 << 22)) res = (u64)((s64)(s32)s->r[op & 15] * (s32)s->r[op >> 8 & 15]);
            else res = (u64)s->r[op & 15] * s->r[op >> 8 & 15];
            if (op & (1 << 21)) res += (u64)s->r[hi] << 32 | s->r[lo];
            s->r[lo] = (u32)res;
            s->r[hi] = (u32)(res >> 32);
            if (op & (1 << 20)) { s->n = res >> 63; s->z = res == 0; }
            DONE((void)0);
        }
        if ((op & 0x0fb00ff0) == 0x01000090) {  // SWP / SWPB
            u32 addr = s->r[op >> 16 & 15];
            if (op & (1 << 22)) { u8 old = DS8(addr); DS8(addr) = (u8)s->r[op & 15]; s->r[op >> 12 & 15] = old; }
            else { u32 old = DS32(addr); DS32(addr) = s->r[op & 15]; s->r[op >> 12 & 15] = old; }
            DONE((void)0);
        }
    }
    if (bits == 0 && (op & 0x90) == 0x90 && (op & 0x60)) {  // halfword / signed / doubleword transfers
        u32 rn = op >> 16 & 15, rd = op >> 12 & 15;
        u32 off = (op & (1 << 22)) ? ((op >> 4 & 0xf0) | (op & 15)) : s->r[op & 15];
        u32 base = reg(s, rn);
        int up = op >> 23 & 1, pre = op >> 24 & 1, wb = op >> 21 & 1, load = op >> 20 & 1;
        u32 addr = pre ? (up ? base + off : base - off) : base;
        u32 sh = op >> 5 & 3;
        if (load) {
            u32 val;
            if (sh == 1) val = rd16(addr);
            else if (sh == 2) val = (u32)(s32)(s8)rd8(addr);
            else val = (u32)(s32)(s16)rd16(addr);
            if (!pre || wb) s->r[rn] = pre ? addr : (up ? base + off : base - off);
            if (rd == 15) { set_pc(s, val, 0); return; }
            s->r[rd] = val;
        } else if (sh == 1) {
            DS16(addr & ~1u) = (u16)reg(s, rd);
            if (!pre || wb) s->r[rn] = pre ? addr : (up ? base + off : base - off);
        } else if (sh == 2) {  // LDRD
            s->r[rd] = rd32(addr);
            s->r[rd + 1] = rd32(addr + 4);
            if (!pre || wb) s->r[rn] = pre ? addr : (up ? base + off : base - off);
        } else {  // STRD
            DS32(addr) = s->r[rd];
            DS32(addr + 4) = s->r[rd + 1];
            if (!pre || wb) s->r[rn] = pre ? addr : (up ? base + off : base - off);
        }
        DONE((void)0);
    }
    if ((op & 0x0fbf0fff) == 0x010f0000) {  // MRS
        DONE(s->r[op >> 12 & 15] = cpsr_of(s));
    }
    if ((op & 0x0db0f000) == 0x0120f000) {  // MSR
        u32 val = (op & (1 << 25)) ? ((op & 255) >> ((op >> 8 & 15) * 2) | (op & 255) << (32 - (op >> 8 & 15) * 2)) : s->r[op & 15];
        if ((op & (1 << 25)) && !((op >> 8) & 15)) val = op & 255;
        if (!(op & (1 << 22))) {
            if (op & (1 << 19)) { s->n = val >> 31; s->z = val >> 30 & 1; s->c = val >> 29 & 1; s->v = val >> 28 & 1; }
            if (op & (1 << 16)) os_cpsr = (os_cpsr & ~0xffu) | (val & 0xdf);
        }
        DONE((void)0);
    }
    if ((op & 0x0f900090) == 0x01000080) {  // SMLAxy / SMULWy / SMLAWy / SMLALxy / SMULxy
        u32 sub = op >> 21 & 3, x = op >> 5 & 1, y = op >> 6 & 1;
        s32 a = (s32)s->r[op & 15], b = (s32)s->r[op >> 8 & 15];
        u32 rd = op >> 16 & 15;
        s32 ah = x ? a >> 16 : (s16)a, bh = y ? b >> 16 : (s16)b;
        if (sub == 0) s->r[rd] = (u32)(ah * bh + (s32)s->r[op >> 12 & 15]);
        else if (sub == 1) {
            s32 w = (s32)(((s64)a * (y ? b >> 16 : (s16)b)) >> 16);
            s->r[rd] = (u32)(x ? w : w + (s32)s->r[op >> 12 & 15]);
        } else if (sub == 2) {
            s64 acc = (s64)((u64)s->r[rd] << 32 | s->r[op >> 12 & 15]) + (s64)ah * bh;
            s->r[op >> 12 & 15] = (u32)acc; s->r[rd] = (u32)((u64)acc >> 32);
        } else s->r[rd] = (u32)(ah * bh);
        DONE((void)0);
    }
    if ((op & 0x0f900ff0) == 0x01000050) {  // QADD/QSUB/QDADD/QDSUB
        s64 a = (s32)s->r[op & 15], b = (s32)s->r[op >> 16 & 15], r;
        u32 sub = op >> 21 & 3;
        if (sub & 2) { b *= 2; if (b > 0x7fffffff) b = 0x7fffffff; if (b < -0x80000000LL) b = -0x80000000LL; }
        r = (sub & 1) ? a - b : a + b;
        if (r > 0x7fffffff) r = 0x7fffffff;
        if (r < -0x80000000LL) r = -0x80000000LL;
        DONE(s->r[op >> 12 & 15] = (u32)r);
    }
    switch (bits) {
    case 0:
    case 1:
        data_processing(s, op);
        if (s->r[15] == pc) s->r[15] = next;
        return;
    case 2:
    case 3: {
        if (bits == 3 && (op & 16)) port_fatal("interpreter: undefined op %08x at %08x", op, pc);
        u32 rn = op >> 16 & 15, rd = op >> 12 & 15, off;
        if (bits == 2) off = op & 0xfff;
        else { int c; off = shift_value(s, s->r[op & 15], op >> 5 & 3, op >> 7 & 31, &c, 1); }
        u32 base = reg(s, rn);
        int up = op >> 23 & 1, pre = op >> 24 & 1, byte = op >> 22 & 1, wb = op >> 21 & 1, load = op >> 20 & 1;
        u32 addr = pre ? (up ? base + off : base - off) : base;
        u32 newbase = up ? base + off : base - off;
        if (load) {
            u32 val = byte ? rd8(addr) : rd32(addr);
            if (!byte && (addr & 3)) { u32 r = (addr & 3) * 8; val = val >> r | val << (32 - r); }
            if (!pre || wb) s->r[rn] = pre ? addr : newbase;
            if (rd == 15) { set_pc(s, val, 0); return; }
            s->r[rd] = val;
        } else {
            u32 val = rd == 15 ? pc + 12 : s->r[rd];
            if (byte) DS8(addr) = (u8)val;
            else DS32(addr & ~3u) = val;
            {
                static u32 wwatch = 1;
                if (wwatch == 1) { const char *w = getenv("WWDIY_WATCH"); wwatch = w ? (u32)strtoul(w, 0, 16) : 0; }
                if (wwatch && (addr & ~3u) == wwatch) port_log("watch %08x = %08x at pc %08x lr %08x", wwatch, val, pc, s->r[14]);
            }
            if (!pre || wb) s->r[rn] = pre ? addr : newbase;
        }
        DONE((void)0);
    }
    case 4: {  // LDM / STM
        u32 rn = op >> 16 & 15, list = op & 0xffff;
        int up = op >> 23 & 1, pre = op >> 24 & 1, wb = op >> 21 & 1, load = op >> 20 & 1;
        int count = __builtin_popcount(list);
        u32 base = s->r[rn];
        u32 start = up ? base : base - count * 4;
        if (up == pre) start += 4;
        u32 addr = start;
        u32 newbase = up ? base + count * 4 : base - count * 4;
        int pc_loaded = 0;
        u32 pc_value = 0;
        if (load) {
            if (wb) s->r[rn] = newbase;
            for (int i = 0; i < 16; ++i)
                if (list >> i & 1) {
                    u32 v = rd32(addr);
                    addr += 4;
                    if (i == 15) { pc_loaded = 1; pc_value = v; }
                    else s->r[i] = v;
                }
        } else {
            for (int i = 0; i < 16; ++i)
                if (list >> i & 1) {
                    DS32(addr) = i == 15 ? pc + 12 : s->r[i];
                    addr += 4;
                }
            if (wb) s->r[rn] = newbase;
        }
        if (pc_loaded) { set_pc(s, pc_value, 0); return; }
        DONE((void)0);
    }
    case 5: {  // B / BL
        s32 off = (s32)(op << 8) >> 6;
        u32 target = pc + 8 + off;
        if (op & (1 << 24)) { s->r[14] = next; set_pc(s, target, 1); }
        else {
            // A branch within the current function keeps interpreting; a
            // branch to another function's entry is a tail call.
            const PortFunc *here = port_containing(pc);
            if (here && target >= here->addr && target < here->addr + here->size) s->r[15] = target;
            else set_pc(s, target, 0);
        }
        return;
    }
    case 6:
        DONE((void)0);  // coprocessor load/store: none on the DS ARM9 we care about
    case 7:
        if (op & (1 << 24)) {  // SWI
            bios_swi(op >> 16 & 0xff, s->r);
            DONE((void)0);
        }
        if (op & 16) {  // MRC / MCR (CP15): caches and protection unit only
            if (op & (1 << 20)) {
                u32 rd = op >> 12 & 15;
                if (rd != 15) s->r[rd] = 0;
            }
        }
        DONE((void)0);
    }
}

u64 arm_run(u32 addr, const u32 *args, int nargs) {
    Arm s;
    memset(&s, 0, sizeof s);
    static const int STACK_WORDS = 65536;  // 256 KB of ARM stack per entry (fiber stacks are 16 MB)
    u32 *stack = (u32 *)__builtin_alloca(STACK_WORDS * 4);
    u32 *sp = stack + STACK_WORDS - 32;
    int extra = nargs > 4 ? nargs - 4 : 0;
    sp -= extra;
    for (int i = 0; i < extra; ++i) sp[i] = args[4 + i];
    for (int i = 0; i < 4 && i < nargs; ++i) s.r[i] = args[i];
    s.r[13] = (u32)(uintptr_t)sp;
    s.r[14] = SENTINEL;
    s.t = addr & 1;
    s.r[15] = addr & ~1u;
    if (s.t) port_fatal("interpreter: Thumb code at %08x is not supported", addr);
    u32 saved_pc = arm_current_pc;
    while (s.r[15] != SENTINEL) {
        if (s.t) port_fatal("interpreter: switched to Thumb at %08x", s.r[15]);
        arm_current_pc = s.r[15];
        exec_arm(&s, rd32(s.r[15]));
    }
    arm_current_pc = saved_pc;
    return (u64)s.r[1] << 32 | s.r[0];
}

// Entry from native code: the trampoline at a DS address is `call
// interp_thunk`, so the thunk knows which function was called (see thunk.s).
extern u64 frame_count;
u64 interp_entry(u32 return_address, const u32 *args) {
    u32 addr = return_address - 5;
    if (port_verbose > 1) { const PortFunc *f = port_find(addr); port_log("interp %08x %s", addr, f ? f->name : "?"); }
    {
        static u32 watch = 1;
        if (watch == 1) { const char *w = getenv("WWDIY_ARGTRACE"); watch = w ? (u32)strtoul(w, 0, 16) : 0; }
        if (watch == addr) port_log("args %08x: %08x %08x %08x %08x (from native) frame %llu", addr, args[0], args[1], args[2], args[3], (unsigned long long)frame_count);
    }
    return arm_run(addr, args, 12);
}
