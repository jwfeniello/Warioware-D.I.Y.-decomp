// The ARM9's I/O registers.
//
// The register pages at 0x04000000 are kept inaccessible and the registers'
// contents live in io_shadow. An access faults; the handler brings what is
// read up to date (timers, VCOUNT, the divider...), carries out the access,
// and acts on what was written (DMA, VRAM banks, the FIFO to the sound CPU,
// the card). The PPU reads the registers from io_shadow.
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"

#define IO_BASE 0x04000000u
#define IO_PAGES 2  // 0x04000000-0x04001fff (both 2D engines, 3D, IPC...)
#define FIFO_BASE 0x04100000u  // IPC receive FIFO and card data

volatile u32 io_ime, io_ie, io_if;

// Register storage. The real pages stay inaccessible; their contents live here.
u8 io_shadow[IO_PAGES * 0x1000];
static u8 fifo_shadow[0x1000];
#define R8(o) (*(volatile u8 *)(io_shadow + (o)))
#define R16(o) (*(volatile u16 *)(io_shadow + (o)))
#define R32(o) (*(volatile u32 *)(io_shadow + (o)))
#define F32(o) (*(volatile u32 *)(fifo_shadow + (o)))
static u8 scratch[8];
static u8 *slot(u32 addr) {
    if (addr >= FIFO_BASE && addr < FIFO_BASE + 0x1000) return fifo_shadow + (addr - FIFO_BASE);
    if (addr >= IO_BASE && addr < IO_BASE + IO_PAGES * 0x1000) return io_shadow + (addr - IO_BASE);
    return scratch;  // other I/O space (3D command ports...): writes are dropped
}
u64 emu_cycles;

enum { CYCLES_PER_LINE = 2130, LINES = 263, CYCLES_PER_FRAME = CYCLES_PER_LINE * LINES };

// ---- timers ----
typedef struct {
    u16 reload, control;
    u64 start;  // emu_cycles when the counter was (re)loaded
} Timer;
static Timer timers[4];
static const int prescale[4] = {0, 6, 8, 10};

static u16 timer_counter(int i) {
    Timer *t = &timers[i];
    if (!(t->control & 0x80) || (t->control & 4)) return t->reload;
    u64 ticks = (emu_cycles - t->start) >> prescale[t->control & 3];
    u32 period = 0x10000 - t->reload;
    return (u16)(t->reload + ticks % period);
}

// Timer overflow interrupts up to the current time.
static u64 timer_next_irq[4];
void io_run_timers(void) {
    for (int i = 0; i < 4; ++i) {
        Timer *t = &timers[i];
        if (!(t->control & 0x80) || (t->control & 4) || !(t->control & 0x40)) continue;
        u64 period = (u64)(0x10000 - t->reload) << prescale[t->control & 3];
        if (!timer_next_irq[i]) timer_next_irq[i] = t->start + period;
        if (emu_cycles >= timer_next_irq[i]) {
            io_if |= 8u << i;
            while (timer_next_irq[i] <= emu_cycles) timer_next_irq[i] += period;
        }
    }
}

u64 io_next_timer_event(void) {
    u64 best = ~0ull;
    for (int i = 0; i < 4; ++i) {
        Timer *t = &timers[i];
        if (!(t->control & 0x80) || (t->control & 4) || !(t->control & 0x40)) continue;
        u64 period = (u64)(0x10000 - t->reload) << prescale[t->control & 3];
        u64 next = timer_next_irq[i] ? timer_next_irq[i] : t->start + period;
        if (next < best) best = next;
    }
    return best;
}

// ---- IPC FIFO (to and from the sound CPU) ----
static u32 recv_fifo[64];
static int recv_head, recv_count;
void arm7_receive(u32 word);  // arm7.c

void io_fifo_push_to_arm9(u32 word) {
    if (recv_count == 64) return;
    recv_fifo[(recv_head + recv_count++) % 64] = word;
    u16 cnt = R16(0x184);
    if (cnt & 0x400) io_if |= 1u << 18;  // receive FIFO not empty
}

// ---- divider and square root ----
static void div_update(void) {
    u32 cnt = R16(0x280);
    s64 num, den;
    switch (cnt & 3) {
    case 0: num = (s32)R32(0x290); den = (s32)R32(0x298); break;
    case 1: num = (s64)((u64)R32(0x294) << 32 | R32(0x290)); den = (s32)R32(0x298); break;
    default: num = (s64)((u64)R32(0x294) << 32 | R32(0x290));
             den = (s64)((u64)R32(0x29c) << 32 | R32(0x298)); break;
    }
    s64 q, r;
    if (den == 0) {
        q = num >= 0 ? -1 : 1;
        r = num;
        if ((cnt & 3) == 0) q = num >= 0 ? (s64)0xffffffffLL : (s64)0xffffffff00000001LL;  // 32-bit: sign of result in high word
        cnt |= 0x4000;
    } else if (num == (s64)0x8000000000000000LL && den == -1) {
        q = num; r = 0; cnt &= ~0x4000u;
    } else {
        q = num / den; r = num % den; cnt &= ~0x4000u;
    }
    R16(0x280) = (u16)(cnt & ~0x8000u);
    R32(0x2a0) = (u32)q; R32(0x2a4) = (u32)((u64)q >> 32);
    R32(0x2a8) = (u32)r; R32(0x2ac) = (u32)((u64)r >> 32);
}

static void sqrt_update(void) {
    u32 cnt = R16(0x2b0);
    u64 v = (cnt & 1) ? ((u64)R32(0x2bc) << 32 | R32(0x2b8)) : R32(0x2b8);
    u64 r = 0, bit = 1ull << 62;
    while (bit > v) bit >>= 2;
    while (bit) {
        if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    R16(0x2b0) = (u16)(cnt & ~0x8000u);
    R32(0x2b4) = (u32)r;
}

// ---- DMA ----
void card_dma_start(int channel);  // card.c

static void dma_run(int ch, int at_vblank) {
    u32 base = 0xb0 + ch * 12;
    u32 cnt = R32(base + 8);
    if (!(cnt & 0x80000000u)) return;
    u32 timing = cnt >> 27 & 7;
    if (timing == 5) { card_dma_start(ch); return; }  // waits for the card
    if (timing == 1 && !at_vblank) return;  // runs at the next vertical blank (io_vblank)
    // H-blank, display-synchronised and the rest: at once, which is close
    // enough for the 2D uploads the game makes with them.
    u32 src = R32(base), dst = R32(base + 4);
    // Below 0x02000000 is ITCM and its mirrors (the SDK's dummy DMA uses 0).
    if (src < 0x02000000) src = 0x01ff8000 + (src & 0x7fff);
    if (dst < 0x02000000) dst = 0x01ff8000 + (dst & 0x7fff);
    u32 count = cnt & 0x1fffff;
    if (!count) count = 0x200000;
    int word = cnt >> 26 & 1, size = word ? 4 : 2;
    int dmode = cnt >> 21 & 3, smode = cnt >> 23 & 3;
    for (u32 i = 0; i < count; ++i) {
        u8 *d = (dst >> 24) == 4 ? slot(dst) : (u8 *)DSPTR(dst), *s = (src >> 24) == 4 ? slot(src) : (u8 *)DSPTR(src);
        if (word) *(u32 *)d = *(u32 *)s;
        else *(u16 *)d = *(u16 *)s;
        if (smode == 0) src += size; else if (smode == 1) src -= size;
        if (dmode == 0 || dmode == 3) dst += size; else if (dmode == 1) dst -= size;
    }
    if (!(cnt & (1u << 25))) cnt &= ~0x80000000u;
    R32(base + 8) = cnt;
    if (cnt & (1u << 30)) io_if |= 0x100u << ch;
}

// ---- reads ----
extern u16 host_keyinput(void);   // main.c
u32 card_read_data(void);         // card.c

static void before_read(u32 addr) {
    u32 off = addr - IO_BASE;
    emu_cycles += 8;  // reads take time; lets polling loops see time pass
    if (addr >= FIFO_BASE) {
        if ((addr & ~3u) == FIFO_BASE) {
            u32 w = 0;
            if (recv_count) { w = recv_fifo[recv_head]; recv_head = (recv_head + 1) % 64; --recv_count; }
            F32(0) = w;
        } else if ((addr & ~3u) == FIFO_BASE + 0x10) {
            F32(0x10) = card_read_data();
        }
        return;
    }
    if (off < 8) {
        u32 line = (u32)(emu_cycles % CYCLES_PER_FRAME) / CYCLES_PER_LINE;
        u16 stat = R16(4) & ~7u;
        if (line >= 192 && line < 262) stat |= 1;
        if ((emu_cycles % CYCLES_PER_LINE) >= 1606) stat |= 2;
        if (line == ((R16(4) >> 8) | (R16(4) & 0x80) << 1)) stat |= 4;
        R16(4) = stat;
        R16(6) = (u16)line;
    } else if (off >= 0x100 && off < 0x110) {
        for (int i = 0; i < 4; ++i) R16(0x100 + 4 * i) = timer_counter(i);
    } else if (off >= 0x180 && off < 0x182) {
        // IPCSYNC: the ARM7's half of the PXI start-up handshake counts down
        // from 8, one step each time the ARM9 echoes its current value.
        static u32 arm7_sync = 8;
        u16 v = R16(0x180);
        if (((v >> 8) & 15) == arm7_sync && arm7_sync > 0) --arm7_sync;
        R16(0x180) = (u16)((v & ~15u) | arm7_sync);
    } else if (off >= 0x130 && off < 0x134) {
        R16(0x130) = host_keyinput();
    } else if (off >= 0x184 && off < 0x188) {
        u16 cnt = R16(0x184) & ~0x430bu;  // status bits, and the write-1-to-clear error flag
        cnt |= 1;  // send FIFO always empty: the sound CPU takes words at once
        cnt |= recv_count ? 0 : 0x100;
        if (recv_count == 64) cnt |= 0x200;
        R16(0x184) = cnt;
    } else if (off >= 0x208 && off < 0x218) {
        R32(0x208) = io_ime;
        R32(0x210) = io_ie;
        R32(0x214) = io_if;
    } else if (off >= 0x280 && off < 0x2b0) {
        div_update();
    } else if (off >= 0x2b0 && off < 0x2c0) {
        sqrt_update();
    } else if (off >= 0x600 && off < 0x604) {
        R32(0x600) = 0x06000000;  // GXSTAT: geometry FIFO empty, engine idle
    }
}

// ---- writes ----
void card_control_write(void);  // card.c

// DMA control words as they were before the write being handled: a channel
// starts only when its enable bit goes from 0 to 1 (the SDK's MI_StopDma
// first clears the timing bits with the channel still enabled, which must
// not start it again as an immediate transfer).
static u32 dma_cnt_before[4];
static void save_dma_cnt(void) {
    for (int ch = 0; ch < 4; ++ch) dma_cnt_before[ch] = R32(0xb8 + ch * 12);
}

static void after_write(u32 addr, u32 old_if) {
    u32 off = addr - IO_BASE;
    if (addr >= FIFO_BASE) {
        void card_write_data(u32 w);
        if ((addr & ~3u) == FIFO_BASE + 0x10) card_write_data(F32(0x10));
        return;
    }
    if (off >= 0xb0 && off < 0xe0) {
        int ch = (off - 0xb0) / 12;
        if (!(dma_cnt_before[ch] & 0x80000000u)) dma_run(ch, 0);
    } else if (off >= 0x100 && off < 0x110) {
        // Only the timer written changes, and its reload only when the
        // reload half was written: the other slots hold the counter values
        // last read, not reloads (taking those shortened the tick timer's
        // period at random, flooding the game with overflow interrupts).
        int i = (off - 0x100) / 4;
        Timer *t = &timers[i];
        u16 control = R16(0x102 + 4 * i);
        if (!(off & 2)) t->reload = R16(0x100 + 4 * i);
        if ((control & 0x80) && !(t->control & 0x80)) { t->start = emu_cycles; timer_next_irq[i] = 0; }
        t->control = control;
    } else if (off >= 0x188 && off < 0x18c) {
        arm7_receive(R32(0x188));
    } else if (off >= 0x184 && off < 0x186) {
        u16 cnt = R16(0x184);
        if (cnt & 8) { recv_count = 0; recv_head = 0; R16(0x184) = cnt & ~8u; }
        if ((cnt & 0x400) && recv_count) io_if |= 1u << 18;
        if ((cnt & 4) ) io_if |= 1u << 17;  // send FIFO empty IRQ (always empty)
    } else if (off >= 0x1a0 && off < 0x1b0) {
        if (off >= 0x1a4 && off < 0x1a8 && (R32(0x1a4) & 0x80000000u)) card_control_write();
    } else if (off >= 0x208 && off < 0x20c) {
        io_ime = R32(0x208) & 1;
    } else if (off >= 0x210 && off < 0x214) {
        io_ie = R32(0x210);
    } else if (off >= 0x214 && off < 0x218) {
        u32 written = R32(0x214);
        io_if = old_if & ~written;  // write 1 to acknowledge
        R32(0x214) = io_if;
    } else if (off >= 0x240 && off < 0x24a) {
        for (int b = 0; b < 10; ++b)
            if (b != 7) vram_cnt_write(b < 7 ? b : b - 1, R8(0x240 + b));
    } else if (off >= 0x280 && off < 0x2b0) {
        div_update();
    } else if (off >= 0x2b0 && off < 0x2c0) {
        sqrt_update();
    }
}

// ---- the fault handler ----
//
// Common instruction forms (mov, movzx/movsx, mov of an immediate, test,
// cmp) are carried out here directly on the register storage: one exception
// per access. Anything else runs with the page briefly opened and filled
// from the storage, under single-step.
static int trace = -1;

static u32 io_load(u32 addr, int size) {
    before_read(addr);
    u8 *s = slot(addr);
    return size == 4 ? *(u32 *)s : size == 2 ? *(u16 *)s : *s;
}

static void io_store(u32 addr, u32 value, int size) {
    u32 old_if = io_if;
    u32 off = addr - IO_BASE;
    u8 *s = slot(addr);
    save_dma_cnt();
    if (size == 4) *(u32 *)s = value; else if (size == 2) *(u16 *)s = (u16)value; else *s = (u8)value;
    if (addr < FIFO_BASE && off >= 0x214 && off < 0x218) {  // IF: write 1 to acknowledge
        u32 written = (u32)value << ((off & 3) * 8);
        if (size == 1) written &= 0xffu << ((off & 3) * 8);
        io_if = old_if & ~written;
        R32(0x214) = io_if;
        return;
    }
    after_write(addr, old_if);
}

static u32 *reg32(CONTEXT *c, int r) {
    switch (r) {
    case 0: return (u32 *)&c->Eax;
    case 1: return (u32 *)&c->Ecx;
    case 2: return (u32 *)&c->Edx;
    case 3: return (u32 *)&c->Ebx;
    case 4: return (u32 *)&c->Esp;
    case 5: return (u32 *)&c->Ebp;
    case 6: return (u32 *)&c->Esi;
    default: return (u32 *)&c->Edi;
    }
}
static u8 *reg8(CONTEXT *c, int r) { return (u8 *)reg32(c, r & 3) + (r >> 2); }

static void set_flags(CONTEXT *c, u32 res, int size, int cf, int of, int af) {
    u32 mask = size == 4 ? 0xffffffffu : size == 2 ? 0xffffu : 0xffu;
    res &= mask;
    u32 f = c->EFlags & ~0x8d5u;
    if (cf) f |= 1;
    if (!__builtin_parity(res & 0xff)) f |= 4;
    if (af) f |= 0x10;
    if (!res) f |= 0x40;
    if (res >> (size * 8 - 1)) f |= 0x80;
    if (of) f |= 0x800;
    c->EFlags = f;
}

static void flags_cmp(CONTEXT *c, u32 a, u32 b, int size) {
    u32 mask = size == 4 ? 0xffffffffu : size == 2 ? 0xffffu : 0xffu, sign = 1u << (size * 8 - 1);
    a &= mask; b &= mask;
    u32 r = (a - b) & mask;
    set_flags(c, r, size, a < b, ((a ^ b) & (a ^ r) & sign) != 0, ((a ^ b ^ r) & 0x10) != 0);
}

static int emulate(CONTEXT *c, u32 addr) {
    u8 *p = (u8 *)(uintptr_t)c->Eip;
    int i = 0, size = 4;
    if (p[i] == 0x66) { size = 2; ++i; }
    u8 op = p[i++];
    int two = 0;
    if (op == 0x0f) { two = 1; op = p[i++]; }
    u8 modrm = p[i++];
    int mod = modrm >> 6, reg = modrm >> 3 & 7, rm = modrm & 7;
    if (mod == 3) return 0;
    if (rm == 4) { u8 sib = p[i++]; if (mod == 0 && (sib & 7) == 5) i += 4; }
    else if (mod == 0 && rm == 5) i += 4;
    if (mod == 1) i += 1; else if (mod == 2) i += 4;
    u32 v;
    if (!two) {
        switch (op) {
        case 0x8b: v = io_load(addr, size); if (size == 4) *reg32(c, reg) = v; else *(u16 *)reg32(c, reg) = (u16)v; break;
        case 0x8a: *reg8(c, reg) = (u8)io_load(addr, 1); break;
        case 0x89: io_store(addr, size == 4 ? *reg32(c, reg) : (u16)*reg32(c, reg), size); break;
        case 0x88: io_store(addr, *reg8(c, reg), 1); break;
        case 0xc7: if (reg) return 0; v = size == 4 ? *(u32 *)(p + i) : *(u16 *)(p + i); i += size; io_store(addr, v, size); break;
        case 0xc6: if (reg) return 0; io_store(addr, p[i], 1); i += 1; break;
        case 0xf6: if (reg) return 0; v = io_load(addr, 1) & p[i]; i += 1; set_flags(c, v, 1, 0, 0, 0); break;
        case 0xf7: if (reg) return 0;
            v = io_load(addr, size) & (size == 4 ? *(u32 *)(p + i) : *(u16 *)(p + i)); i += size; set_flags(c, v, size, 0, 0, 0); break;
        case 0x85: v = io_load(addr, size) & *reg32(c, reg); set_flags(c, v, size, 0, 0, 0); break;
        case 0x84: v = io_load(addr, 1) & *reg8(c, reg); set_flags(c, v, 1, 0, 0, 0); break;
        case 0x80: if (reg != 7) return 0; flags_cmp(c, io_load(addr, 1), p[i], 1); i += 1; break;
        case 0x83: if (reg != 7) return 0; flags_cmp(c, io_load(addr, size), (u32)(s32)(s8)p[i], size); i += 1; break;
        case 0x81: if (reg != 7) return 0;
            flags_cmp(c, io_load(addr, size), size == 4 ? *(u32 *)(p + i) : *(u16 *)(p + i), size); i += size; break;
        case 0x39: flags_cmp(c, io_load(addr, size), *reg32(c, reg), size); break;
        case 0x3b: flags_cmp(c, *reg32(c, reg), io_load(addr, size), size); break;
        case 0x38: flags_cmp(c, io_load(addr, 1), *reg8(c, reg), 1); break;
        case 0x3a: flags_cmp(c, *reg8(c, reg), io_load(addr, 1), 1); break;
        default: return 0;
        }
    } else {
        switch (op) {
        case 0xb6: *reg32(c, reg) = io_load(addr, 1); break;
        case 0xb7: *reg32(c, reg) = io_load(addr, 2); break;
        case 0xbe: *reg32(c, reg) = (u32)(s32)(s8)io_load(addr, 1); break;
        case 0xbf: *reg32(c, reg) = (u32)(s32)(s16)io_load(addr, 2); break;
        default: return 0;
        }
    }
    c->Eip += (DWORD)i;
    return 1;
}

static u32 pending_addr;
static int stepping;

static void protect(int open) {
    DWORD old;
    VirtualProtect(DSPTR(IO_BASE), IO_PAGES * 0x1000, open ? PAGE_READWRITE : PAGE_NOACCESS, &old);
    VirtualProtect(DSPTR(FIFO_BASE), 0x1000, open ? PAGE_READWRITE : PAGE_NOACCESS, &old);
}

// Division by zero (and INT_MIN / -1) in native code. On the DS division is
// a library routine (_s32_div_f, RuntimeU32Div) that never traps; natively
// it is a 32-bit div or idiv, which does. Give the retail routine's result
// (as hle.c's versions do) and step over the instruction.
static LONG divide_fault(CONTEXT *c, int overflow) {
    const u8 *p = (const u8 *)(uintptr_t)c->Eip;
    if (p[0] != 0xf7) return EXCEPTION_CONTINUE_SEARCH;  // only 32-bit div/idiv
    u8 modrm = p[1], mod = modrm >> 6, rm = modrm & 7, op = (modrm >> 3) & 7;
    if (op != 6 && op != 7) return EXCEPTION_CONTINUE_SEARCH;
    u32 len = 2;
    if (mod != 3) {
        if (rm == 4) {
            ++len;
            if (mod == 0 && (p[2] & 7) == 5) len += 4;
        }
        if (mod == 0 && rm == 5) len += 4;
        if (mod == 1) len += 1;
        if (mod == 2) len += 4;
    }
    u32 n = c->Eax;
    if (overflow) {  // INT_MIN / -1
        c->Eax = n;
        c->Edx = 0;
    } else if (op == 7) {  // idiv
        c->Eax = (s32)n < 0 ? 1u : 0xffffffffu;
        c->Edx = n;
    } else {  // div
        c->Eax = 0xffffffffu;
        c->Edx = n;
    }
    if (port_verbose) {
        int describe(u32 pc, char *out, size_t n);
        char where[300] = "?";
        describe(c->Eip, where, sizeof where);
        port_log("division by %s at %s: retail result", overflow ? "-1 overflow" : "zero", where);
    }
    c->Eip += len;
    return EXCEPTION_CONTINUE_EXECUTION;
}

unsigned io_fault_count, io_step_count;  // timing logs
static LONG CALLBACK fault(EXCEPTION_POINTERS *e) {
    DWORD code = e->ExceptionRecord->ExceptionCode;
    if (code == EXCEPTION_ACCESS_VIOLATION) {
        u32 addr = (u32)e->ExceptionRecord->ExceptionInformation[1];
        int inside = (addr >= IO_BASE && addr < IO_BASE + IO_PAGES * 0x1000) || (addr >= FIFO_BASE && addr < FIFO_BASE + 0x1000);
        if (!inside) return EXCEPTION_CONTINUE_SEARCH;
        if (trace < 0) trace = getenv("WWDIY_IOTRACE") ? atoi(getenv("WWDIY_IOTRACE")) : 0;
        static u32 trace_addr = 1;
        if (trace_addr == 1) trace_addr = getenv("WWDIY_IOTRACE_ADDR") ? (u32)strtoul(getenv("WWDIY_IOTRACE_ADDR"), 0, 16) : 0;
        if (trace && (!trace_addr || (addr & ~3u) == (trace_addr & ~3u))) {
            int describe(u32 pc, char *out, size_t n);
            char where[300] = "?";
            if (trace > 1) describe(e->ContextRecord->Eip, where, sizeof where);
            port_log("io %s %08x at eip %08lx %s", e->ExceptionRecord->ExceptionInformation[0] ? "write" : "read", addr,
                     e->ContextRecord->Eip, where);
        }
        ++io_fault_count;
        if (emulate(e->ContextRecord, addr)) return EXCEPTION_CONTINUE_EXECUTION;
        ++io_step_count;
        // Anything else: run it on the real page, filled from the storage.
        if (stepping) port_fatal("nested I/O access at %08x", addr);
        if (!e->ExceptionRecord->ExceptionInformation[0]) before_read(addr);
        protect(1);
        memcpy(DSPTR(IO_BASE), io_shadow, sizeof io_shadow);
        memcpy(DSPTR(FIFO_BASE), fifo_shadow, sizeof fifo_shadow);
        pending_addr = addr;
        stepping = 1;
        e->ContextRecord->EFlags |= 0x100;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code == EXCEPTION_SINGLE_STEP && stepping) {
        u32 addr = pending_addr & ~3u;
        u8 *real = (u8 *)DSPTR(addr), *s = slot(addr);
        int wrote = memcmp(real, s, 4) != 0;
        u32 old_if = io_if;
        save_dma_cnt();
        memcpy(io_shadow, DSPTR(IO_BASE), sizeof io_shadow);
        memcpy(fifo_shadow, DSPTR(FIFO_BASE), sizeof fifo_shadow);
        stepping = 0;
        protect(0);
        if (wrote) {
            if (addr >= IO_BASE && addr - IO_BASE == 0x214) { io_if = old_if & ~R32(0x214); R32(0x214) = io_if; }
            else after_write(pending_addr, old_if);
        }
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code == EXCEPTION_INT_DIVIDE_BY_ZERO || code == EXCEPTION_INT_OVERFLOW)
        return divide_fault(e->ContextRecord, code == EXCEPTION_INT_OVERFLOW);
    return EXCEPTION_CONTINUE_SEARCH;
}

void io_init(void) {
    memset(io_shadow, 0, sizeof io_shadow);
    memset(fifo_shadow, 0, sizeof fifo_shadow);
    R16(0x130) = 0x3ff;
    R16(0x184) = 0x0101;
    R16(0x304) = 0x820f;  // POWCNT1 (display on, A on top)
    AddVectoredExceptionHandler(1, fault);
    protect(0);
}

u32 io_read(u32 addr, int size) {
    u8 *s = slot(addr);
    return size == 4 ? *(u32 *)s : size == 2 ? *(u16 *)s : *s;
}
void io_write(u32 addr, u32 value, int size) {
    u8 *s = slot(addr);
    if (size == 4) *(u32 *)s = value; else if (size == 2) *(u16 *)s = (u16)value; else *s = (u8)value;
}
void io_open_for_host(int open) { (void)open; }

void io_raise_irq(u32 mask) { io_if |= mask; }

// Called by the host at the start of each frame's vertical blank.
void io_vblank(void) {
    if (R16(4) & 8) io_if |= 1;
    for (int ch = 0; ch < 4; ++ch)
        if ((R32(0xb8 + ch * 12) >> 27 & 7) == 1) dma_run(ch, 1);
}
