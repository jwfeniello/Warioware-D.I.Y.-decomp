// The parts of NitroSDK's OS that are ARM assembly on the DS: thread
// contexts, interrupt enable bits, the IRQ handler and Halt.
//
// Every SDK thread context gets a Windows fiber. OS_SaveContext records the
// running fiber; OS_LoadContext switches to the context's fiber, creating it
// the first time from the entry point OS_InitContext stored. The SDK's own
// scheduler (os_thread.c, compiled natively) decides which thread runs, so
// thread behaviour is the game's.
//
// The "hardware" (display timing, timers, the sound CPU) runs on the host
// fiber. Game threads hand control to it when the SDK halts the CPU (its idle
// thread calls OS_Halt), and interrupts are delivered when control comes back.
#include <windows.h>
#include <string.h>
#include "ds.h"
unsigned os_switch_count;  // thread switches (timing logs)
#include "port_symbols.h"

#define HLE_FN(name) hle_##name

u32 os_cpsr = 0x1f;  // system mode, interrupts enabled: where crt0 leaves the CPU
int os_irq_mode;

// ---- contexts and fibers ----
enum { CTX_CPSR = 0, CTX_R = 4, CTX_SP = 0x38, CTX_LR = 0x3c, CTX_PC4 = 0x40 };

typedef struct {
    u32 ctx;
    void *fiber;
    int fresh;
    u32 trace[8];  // return addresses when it last switched away (debugging)
} ContextFiber;

static ContextFiber fibers[64];
static void *zombies[64];
static int zombie_count;
extern void *host_fiber;

static ContextFiber *fiber_slot(u32 ctx) {
    for (int i = 0; i < 64; ++i)
        if (fibers[i].ctx == ctx) return &fibers[i];
    for (int i = 0; i < 64; ++i)
        if (!fibers[i].ctx) { fibers[i].ctx = ctx; return &fibers[i]; }
    port_fatal("too many thread contexts");
    return 0;
}

// A context re-initialised for a new thread leaves its old fiber behind. It
// is never deleted: it may be the fiber that halted, or be suspended inside a
// call that the scheduler will not resume; a few stacks of address space are
// the price of never switching to freed memory.
static void retire(void *fiber) {
    if (fiber && zombie_count < 64) zombies[zombie_count++] = fiber;
}

void os_reap_fibers(void) {}

static void WINAPI thread_entry(void *param) {
    ULONG guarantee = 64 * 1024;
    SetThreadStackGuarantee(&guarantee);
    u32 ctx = (u32)(uintptr_t)param;
    u32 pc = DS32(ctx + CTX_PC4) - 4, arg = DS32(ctx + CTX_R), lr = DS32(ctx + CTX_LR);
    os_cpsr = DS32(ctx + CTX_CPSR);
    ((void (*)(u32))port_native(pc))(arg);
    if (lr) ((void (*)(void))port_native(lr))();  // OS_ExitThread
    port_fatal("thread %08x returned", ctx);
}

void HLE_FN(OS_InitContext)(u32 ctx, u32 pc, u32 sp) {
    DS32(ctx + CTX_PC4) = pc + 4;
    DS32(ctx + CTX_SP) = sp;
    DS32(ctx + CTX_CPSR) = 0x1f | ((pc & 1) ? 0x20 : 0);
    for (int i = 0; i < 13; ++i) DS32(ctx + CTX_R + 4 * i) = 0;
    DS32(ctx + CTX_LR) = 0;
    ContextFiber *f = fiber_slot(ctx);
    if (f->fiber) retire(f->fiber);
    f->fiber = 0;
    f->fresh = 1;
}

int HLE_FN(OS_SaveContext)(u32 ctx) {
    ContextFiber *f = fiber_slot(ctx);
    f->fiber = GetCurrentFiber();
    f->fresh = 0;
    DS32(ctx + CTX_CPSR) = os_cpsr;
    if (port_verbose) {
        // Remember where this thread stopped (return addresses into game code).
        u32 *sp = (u32 *)__builtin_frame_address(0);
        int n = 0;
        extern u32 game_code_lo_, game_code_hi_;
        u32 *top = (u32 *)((NT_TIB *)NtCurrentTeb())->StackBase;
        for (int i = 0; sp + i < top && n < 8; ++i)
            if (sp[i] >= game_code_lo_ && sp[i] < game_code_hi_) f->trace[n++] = sp[i];
        while (n < 8) f->trace[n++] = 0;
    }
    return 0;
}

void os_dump_threads(void) {
    int describe(u32 pc, char *out, size_t n);
    for (int i = 0; i < 64; ++i) {
        if (!fibers[i].ctx || !fibers[i].trace[0]) continue;
        char line[1024] = "", name[300];
        for (int k = 0; k < 5 && fibers[i].trace[k]; ++k) {
            describe(fibers[i].trace[k], name, sizeof name);
            strncat(line, " < ", sizeof line - strlen(line) - 1);
            strncat(line, name, sizeof line - strlen(line) - 1);
        }
        port_log("  thread %08x waits in%s", fibers[i].ctx, line);
    }
}

void HLE_FN(OS_LoadContext)(u32 ctx) {
    ContextFiber *f = fiber_slot(ctx);
    if (f->fresh || !f->fiber) {
        f->fiber = CreateFiberEx(64 * 1024, 16 * 1024 * 1024, 0, thread_entry, (void *)(uintptr_t)ctx);
        if (!f->fiber) port_fatal("CreateFiber failed");
        f->fresh = 0;
    }
    os_cpsr = DS32(ctx + CTX_CPSR);
    if (port_verbose > 1) port_log("load context %08x fiber %p (from %p)", ctx, f->fiber, GetCurrentFiber());
    if (f->fiber != GetCurrentFiber()) { ++os_switch_count; SwitchToFiber(f->fiber); }
}

// ---- interrupt enable bits ----
static void maybe_deliver(void) {
    if (!os_irq_mode && !(os_cpsr & 0x80) && io_ime && (io_ie & io_if)) os_deliver_irqs();
}

u32 HLE_FN(OS_DisableInterrupts)(void) { u32 p = os_cpsr & 0x80; os_cpsr |= 0x80; return p; }
u32 HLE_FN(OS_EnableInterrupts)(void) { u32 p = os_cpsr & 0x80; os_cpsr &= ~0x80u; maybe_deliver(); return p; }
u32 HLE_FN(OS_RestoreInterrupts)(u32 state) {
    u32 p = os_cpsr & 0x80;
    os_cpsr = (os_cpsr & ~0x80u) | (state & 0x80);
    maybe_deliver();
    return p;
}
u32 HLE_FN(OS_DisableInterrupts_IrqAndFiq)(void) { u32 p = os_cpsr & 0xc0; os_cpsr |= 0xc0; return p; }
u32 HLE_FN(OS_RestoreInterrupts_IrqAndFiq)(u32 state) {
    u32 p = os_cpsr & 0xc0;
    os_cpsr = (os_cpsr & ~0xc0u) | (state & 0xc0);
    maybe_deliver();
    return p;
}
u32 HLE_FN(OS_GetCpsrIrq)(void) { return os_cpsr & 0x80; }
u32 HLE_FN(OS_GetProcMode)(void) { return os_cpsr & 0x1f; }
void HLE_FN(OS_Halt)(void);
void HLE_FN(OS_SpinWait)(u32 cycles) {
    emu_cycles += cycles;
    // Loops that wait for the ARM7 this way (SND_RecvCommandReply) can last
    // longer than a frame: the hardware goes on meanwhile.
    if (!os_irq_mode && !(os_cpsr & 0x80) && emu_cycles >= (frame_count + 1) * CYCLES_PER_FRAME) HLE_FN(OS_Halt)();
}

// ---- IRQ dispatch (OS_IrqHandler + OS_IrqHandler_ThreadSwitch) ----
enum { TI_RESCHEDULE = 0, TI_IRQDEPTH = 2, TI_CURRENT = 4, TI_LIST = 8, TI_SWITCHCB = 12 };
enum { TH_STATE = 0x64, TH_NEXT = 0x68, TH_QUEUE = 0x78, TH_LINK_PREV = 0x7c, TH_LINK_NEXT = 0x80 };
enum { THREAD_READY = 1 };

static void thread_switch(void) {
    u32 info = SYM_OSi_ThreadInfo;
    u32 q = SYM_OSi_IrqThreadQueue;
    u32 t = DS32(q);
    if (t) {
        while (t) {
            u32 next = DS32(t + TH_LINK_NEXT);
            DS32(t + TH_STATE) = THREAD_READY;
            DS32(t + TH_QUEUE) = 0;
            DS32(t + TH_LINK_PREV) = 0;
            DS32(t + TH_LINK_NEXT) = 0;
            t = next;
        }
        DS32(q) = DS32(q + 4) = 0;
        DS16(info + TI_RESCHEDULE) = 1;
    }
    if (!DS16(info + TI_RESCHEDULE)) return;
    DS16(info + TI_RESCHEDULE) = 0;
    u32 next = DS32(info + TI_LIST);
    while (next && DS32(next + TH_STATE) != THREAD_READY) next = DS32(next + TH_NEXT);
    u32 cur = DS32(info + TI_CURRENT);
    if (!next || next == cur) return;
    u32 cb = DS32(info + TI_SWITCHCB);
    if (cb) ((void (*)(u32, u32))port_native(cb))(cur, next);
    DS32(info + TI_CURRENT) = next;
    // The interrupted thread resumes here when it is switched back to.
    HLE_FN(OS_SaveContext)(cur);
    HLE_FN(OS_LoadContext)(next);
}

void os_deliver_irqs(void) {
    if (os_irq_mode) return;
    u32 saved = os_cpsr;
    os_irq_mode = 1;
    os_cpsr = (os_cpsr & ~0x1fu) | 0x12 | 0x80;
    while (io_ime && (io_ie & io_if)) {
        u32 pending = io_ie & io_if;
        int bit = __builtin_ctz(pending);
        io_if &= ~(1u << bit);
        u32 fn = DS32(SYM_OS_IRQTable + 4 * bit);
        if (fn) ((void (*)(void))port_native(fn))();
    }
    os_cpsr = saved;
    os_irq_mode = 0;
    thread_switch();
}

void HLE_FN(OS_IrqHandler)(void) { os_deliver_irqs(); }

// ---- Halt: let the hardware run until an interrupt is pending ----
void *halted_fiber;

const PortFunc *native_owner(u32 pc);
void HLE_FN(OS_Halt)(void) {
    static int logged;
    if (port_verbose && logged++ < 5) {
        u32 ra = (u32)(uintptr_t)__builtin_return_address(0);
        const PortFunc *f = native_owner(ra);
        port_log("halt from %s %08x (IME %u IE %08x cpsr %02x) lockflags %08x %08x", f ? f->name : "?", f ? f->addr : 0,
                 io_ime, io_ie, os_cpsr & 0xff, DS32(0x027fffb0), DS32(0x027fffb4));
        void port_backtrace(u32 esp);
        port_backtrace((u32)(uintptr_t)__builtin_frame_address(0));
    }
    halted_fiber = GetCurrentFiber();
    if (port_verbose > 1) port_log("halt: fiber %p to host %p", halted_fiber, host_fiber);
    SwitchToFiber(host_fiber);
    maybe_deliver();
}

// Called (via irq_inject_entry) on the game thread when an interrupt became
// pending while it was running game code without halting.
volatile int os_irq_injected;
void os_async_irq(void) {
    maybe_deliver();
    os_irq_injected = 0;
}
