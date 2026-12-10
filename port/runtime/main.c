// WarioWare: D.I.Y., natively. Boots the game's ARM9 code from the ROM the
// way the DS does, then runs the "hardware" on this (host) fiber: display
// timing, interrupts, the sound CPU and the screen.
//
//   wwdiy.exe [rom.nds]
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"
#include "port_symbols.h"

int port_verbose;
static volatile u64 watchdog_frames;
extern volatile int os_irq_injected;
extern int os_irq_mode;
const char *port_rom_path;
void *host_fiber;
extern void *halted_fiber;
void io_run_timers(void);
u64 io_next_timer_event(void);
void io_vblank(void);
void io_open_for_host(int open);
void os_reap_fibers(void);
void arm7_init(void);
void arm7_frame(void);
void arm7_input_frame(void);
void interp_thunk(void);

void port_log(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    fflush(stderr);
}

void port_fatal(const char *fmt, ...) {
    char msg[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    fprintf(stderr, "fatal: %s\n", msg);
    fflush(stderr);
    if (!getenv("WWDIY_NOBOX")) MessageBoxA(0, msg, "wwdiy", MB_ICONERROR);
    ExitProcess(1);
}

void port_unresolved(const char *name) { port_fatal("called unresolved symbol %s", name); }

// ---- the function table ----
// port_funcs is sorted by (module, address); lookups by address consider only
// modules currently loaded (overlays share addresses).
static u8 loaded[64];

static const PortFunc *search(u32 addr, int containing) {
    const PortFunc *best = 0;
    int lo = 0, hi = port_func_count - 1;
    // Binary search within each loaded module's slice: the table is short
    // enough per module that a linear pass over modules is fine.
    for (int m = 0; m < 64; ++m) {
        if (!loaded[m]) continue;
        lo = 0, hi = port_func_count - 1;
        int first = -1;
        while (lo <= hi) {  // first entry of module m
            int mid = (lo + hi) / 2;
            if (port_funcs[mid].module < m) lo = mid + 1;
            else { if (port_funcs[mid].module == m) first = mid; hi = mid - 1; }
        }
        if (first < 0) continue;
        lo = first, hi = port_func_count - 1;
        int found = -1;
        while (lo <= hi) {  // last entry of module m with addr <= target
            int mid = (lo + hi) / 2;
            if (port_funcs[mid].module > m || port_funcs[mid].addr > addr) hi = mid - 1;
            else { found = mid; lo = mid + 1; }
        }
        if (found < 0) continue;
        const PortFunc *f = &port_funcs[found];
        if (f->addr == addr) return f;
        if (containing && addr < f->addr + f->size) best = f;
    }
    return containing ? best : 0;
}

const PortFunc *port_find(u32 addr) { return search(addr & ~1u, 0); }
const PortFunc *port_containing(u32 addr) { return search(addr & ~1u, 1); }

void *port_native(u32 addr) {
    if (addr < 0x01ff8000 || addr >= 0x02800000) return DSPTR(addr);  // a native pointer
    const PortFunc *f = port_find(addr);
    if (f && f->kind != FN_INTERP) return f->native;
    return DSPTR(addr);  // the trampoline (interpreter or native)
}

// ---- trampolines ----
// Retail code bytes under each trampoline, for the interpreter.
#define SHADOW_BASE 0x01ff8000u
#define SHADOW_SIZE 0x00808000u
static u8 *shadow;      // copy of the original bytes
static u8 *shadow_mark; // 1 per word: shadow holds the retail bytes

int port_is_code(u32 addr) {
    u32 o = addr - SHADOW_BASE;
    return o < SHADOW_SIZE && shadow_mark[o >> 2];
}
u32 port_pristine32(u32 addr) { return *(u32 *)(shadow + ((addr - SHADOW_BASE) & ~3u)); }

static void patch(u32 at, u8 op, void *to) {
    u32 o = at - SHADOW_BASE;
    for (u32 k = o & ~3u; k < o + 8; k += 4) {
        if (!shadow_mark[k >> 2]) {
            *(u32 *)(shadow + k) = *(u32 *)(uintptr_t)(SHADOW_BASE + k);
            shadow_mark[k >> 2] = 1;
        }
    }
    u8 *p = (u8 *)(uintptr_t)at;
    p[0] = op;
    *(s32 *)(p + 1) = (s32)((u8 *)to - (p + 5));
}

static void install_entries(int module);

void port_install_module(int module) {
    loaded[module] = 1;
    // Fresh code was loaded: forget any old shadow for its range.
    for (int i = 0; i < port_func_count; ++i) {
        const PortFunc *f = &port_funcs[i];
        if (f->module != module) continue;
        u32 o = f->addr - SHADOW_BASE;
        if (o < SHADOW_SIZE) memset(shadow_mark + (o >> 2), 0, (f->size + 3) / 4 + 2);
    }
    for (int i = 0; i < port_func_count; ++i) {
        const PortFunc *f = &port_funcs[i];
        if (f->module != module) continue;
        u32 at = f->addr | f->thumb;
        if (f->size < 5 && !f->thumb) {  // every such function is `bx lr`: no room for a jump
            u32 o = at - SHADOW_BASE;
            if (!shadow_mark[o >> 2]) { *(u32 *)(shadow + (o & ~3u)) = DS32(at & ~3u); shadow_mark[o >> 2] = 1; }
            DS8(at) = 0xc3;
        } else if (f->kind == FN_INTERP) patch(at, 0xe8, (void *)interp_thunk);  // call: thunk sees the address
        else patch(at, 0xe9, f->native);                                 // jmp
    }
    install_entries(module);
}

void port_unload_module(int module) { loaded[module] = 0; }

extern const u32 port_entries[][2];
extern const int port_entry_count;
static void install_entries(int module) {
    for (int i = 0; i < port_entry_count; ++i)
        if ((int)port_entries[i][0] == module) patch(port_entries[i][1], 0xe8, (void *)interp_thunk);
}

// ---- boot ----
static void boot_load(void) {
    u32 off = *(u32 *)(rom + 0x20), ram = *(u32 *)(rom + 0x28), size = *(u32 *)(rom + 0x2c);
    port_log("boot: arm9 %08x <- rom %x (%x bytes)", ram, off, size);
    memcpy(DSPTR(ram), rom + off, size);
    port_log("boot: copied");
    // Autoload (ITCM, DTCM) and BSS, as crt0 does (module parameters at 0x02000b9c).
    u32 params = 0x02000b9c;
    u32 list = DS32(params), list_end = DS32(params + 4), data = DS32(params + 8);
    u32 bss = DS32(params + 12), bss_end = DS32(params + 16);
    for (u32 e = list; e < list_end; e += 12) {
        u32 dst = DS32(e), len = DS32(e + 4), zero = DS32(e + 8);
        memmove(DSPTR(dst), DSPTR(data), len);
        memset(DSPTR(dst + len), 0, zero);
        data += len;
    }
    memset(DSPTR(bss), 0, bss_end - bss);
    // What the firmware leaves in shared main memory.
    memcpy(DSPTR(0x027ffe00), rom, 0x170);
    extern const u32 card_chip_id;
    DS32(0x027ff800) = DS32(0x027ffc00) = DS32(0x027ff804) = DS32(0x027ffc04) = card_chip_id;
    DS16(0x027ff808) = DS16(0x027ffc08) = *(u16 *)(rom + 0x15e);  // header CRC
    DS16(0x027ffc40) = 1;                                       // booted from a card
    // Owner information (NVRAM user settings): English, touch calibration
    // such that ADC = 16 x pixel.
    u32 u = 0x027ffc80;
    memset(DSPTR(u), 0, 0x70);
    DS8(u) = 5;
    DS8(u + 2) = 1; DS8(u + 3) = 1;
    const char *name = "Player";
    for (int i = 0; name[i]; ++i) DS16(u + 6 + 2 * i) = (u8)name[i];
    DS16(u + 0x1a) = (u16)strlen(name);
    DS16(u + 0x58) = 32 * 16; DS16(u + 0x5a) = 32 * 16; DS8(u + 0x5c) = 32; DS8(u + 0x5d) = 32;
    DS16(u + 0x5e) = 224 * 16; DS16(u + 0x60) = 160 * 16; DS8(u + 0x62) = 224; DS8(u + 0x63) = 160;
    DS16(u + 0x64) = 1;  // language: English
}

static void WINAPI game_main(void *unused) {
    (void)unused;
    ULONG guarantee = 64 * 1024;
    SetThreadStackGuarantee(&guarantee);
    // The end of crt0: IRQ vector, then the same three calls the retail
    // startup makes (an empty hook, InitSystemAndHeap - which runs OS_Init -
    // and the static initialisers), then NitroMain.
    DS32(0x027e3ffc) = 0x01ffdedc;  // OS_IrqHandler
    ((void (*)(void))port_native(0x020b48b4))();
    ((void (*)(void))port_native(0x0200115c))();
    if (getenv("WWDIY_CTORTRACE")) {
        for (u32 p = 0x020bfc08; DS32(p); p += 4) {
            port_log("ctor %08x (slot 5 = %08x)", DS32(p), DS32(0x020bfc1c));
            ((void (*)(void))port_native(DS32(p)))();
        }
    } else
        ((void (*)(void))port_native(0x020b5ea4))();
    if (port_verbose) port_log("NitroMain");
    ((void (*)(void))port_native(0x02000c50))();
    port_fatal("NitroMain returned");
}

// ---- host: window, input, frame loop ----
volatile int host_touch, host_touch_x, host_touch_y;
volatile u16 host_keys;
static u32 screen_top[256 * 192], screen_bottom[256 * 192];
static HWND window;
enum { SCALE = 2 };

u16 host_keyinput(void) { return (u16)(~host_keys & 0x3ff); }

static const struct { int vk; u16 bit; } keymap[] = {
    {'X', 1}, {'Z', 2}, {VK_SHIFT, 4}, {VK_RETURN, 8}, {VK_RIGHT, 16}, {VK_LEFT, 32}, {VK_UP, 64},
    {VK_DOWN, 128}, {'W', 256}, {'Q', 512}, {'S', 1024}, {'A', 2048},
};

static LRESULT CALLBACK wndproc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    switch (m) {
    case WM_LBUTTONDOWN: SetCapture(w); host_touch = 1; /* fall through */
    case WM_MOUSEMOVE: {
        int x = (short)LOWORD(lp) / SCALE, y = (short)HIWORD(lp) / SCALE - 192;
        host_touch_x = x < 0 ? 0 : x > 255 ? 255 : x;
        host_touch_y = y < 0 ? 0 : y > 191 ? 191 : y;
        if (m == WM_LBUTTONDOWN && y < 0) host_touch = 0;
        return 0;
    }
    case WM_LBUTTONUP: ReleaseCapture(); host_touch = 0; return 0;
    case WM_KEYDOWN:
    case WM_KEYUP:
        for (size_t i = 0; i < sizeof keymap / sizeof *keymap; ++i)
            if ((int)wp == keymap[i].vk) {
                if (m == WM_KEYDOWN) host_keys |= keymap[i].bit; else host_keys &= ~keymap[i].bit;
            }
        if (wp == VK_ESCAPE) PostQuitMessage(0);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(w, &ps);
        BITMAPINFO bi = {0};
        bi.bmiHeader.biSize = sizeof bi.bmiHeader;
        bi.bmiHeader.biWidth = 256;
        bi.bmiHeader.biHeight = -192;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        StretchDIBits(dc, 0, 0, 256 * SCALE, 192 * SCALE, 0, 0, 256, 192, screen_top, &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(dc, 0, 192 * SCALE, 256 * SCALE, 192 * SCALE, 0, 0, 256, 192, screen_bottom, &bi, DIB_RGB_COLORS, SRCCOPY);
        EndPaint(w, &ps);
        return 0;
    }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(w, m, wp, lp);
}

static void dump_bmp(const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) return;
    BITMAPFILEHEADER fh = {0};
    BITMAPINFOHEADER ih = {0};
    ih.biSize = sizeof ih; ih.biWidth = 256; ih.biHeight = -384; ih.biPlanes = 1; ih.biBitCount = 32;
    fh.bfType = 0x4d42; fh.bfOffBits = sizeof fh + sizeof ih; fh.bfSize = fh.bfOffBits + 256 * 384 * 4;
    fwrite(&fh, sizeof fh, 1, f); fwrite(&ih, sizeof ih, 1, f);
    fwrite(screen_top, sizeof screen_top, 1, f); fwrite(screen_bottom, sizeof screen_bottom, 1, f);
    fclose(f);
}

enum { CYCLES_PER_FRAME = 560190, VBLANK_START = 192 * 2130 };

// Run the hardware for one frame, giving the CPU back whenever an interrupt
// it can take is pending.
static u64 frame_count;
static void run_frame(void) {
    u64 frame_base = frame_count * CYCLES_PER_FRAME;
    u64 vblank = frame_base + VBLANK_START, end = frame_base + CYCLES_PER_FRAME;
    int vblank_done = 0;
    for (;;) {
        u64 next = vblank_done ? end : vblank;
        u64 t = io_next_timer_event();
        if (t < next) next = t;
        if (emu_cycles < next) emu_cycles = next;
        io_run_timers();
        if (!vblank_done && emu_cycles >= vblank) {
            vblank_done = 1;
            io_open_for_host(1);
            ppu_render(screen_top, screen_bottom);
            io_open_for_host(0);
            io_vblank();
            arm7_input_frame();
            arm7_frame();
        }
        if (io_ime && (io_ie & io_if)) {
            if (port_verbose > 1) port_log("host: resume %p", halted_fiber);
            SwitchToFiber(halted_fiber);  // the halted CPU takes the interrupt
            os_reap_fibers();
            continue;
        }
        if (emu_cycles >= end) break;
    }
    ++frame_count;
    watchdog_frames = frame_count;
    {
        extern int ppu_debug, ppu_opaque[2][5];
        ppu_debug = port_verbose;
        if (frame_count % 60 == 59) memset(ppu_opaque, 0, sizeof ppu_opaque);
    }
    if (port_verbose && frame_count % 60 == 0) {
        io_open_for_host(1);
        port_log("frame %llu: DISPCNT %08x/%08x POWCNT %04x IME %u IE %08x IF %08x DISPSTAT %04x MB %04x/%04x",
                 (unsigned long long)frame_count, io_read(0x04000000, 4), io_read(0x04001000, 4), io_read(0x04000304, 2), io_ime, io_ie,
                 io_if, io_read(0x04000004, 2), io_read(0x0400006c, 2), io_read(0x0400106c, 2));
        io_open_for_host(0);
        int bg = 0, obj = 0, oam = 0, pal = 0;
        for (u32 a = 0x06000000; a < 0x06080000; a += 4) bg += DS32(a) != 0;
        for (u32 a = 0x06400000; a < 0x06440000; a += 4) obj += DS32(a) != 0;
        for (u32 a = 0x07000000; a < 0x07000400; a += 8) oam += (DS16(a) & 0x300) != 0x200;
        for (u32 a = 0x05000000; a < 0x05000800; a += 2) pal += DS16(a) != 0;
        extern int ppu_debug, ppu_opaque[2][5];
        port_log("  opaque pixels A: %d %d %d %d obj %d | B: %d %d %d %d obj %d", ppu_opaque[0][0], ppu_opaque[0][1],
                 ppu_opaque[0][2], ppu_opaque[0][3], ppu_opaque[0][4], ppu_opaque[1][0], ppu_opaque[1][1], ppu_opaque[1][2],
                 ppu_opaque[1][3], ppu_opaque[1][4]);
        port_log("  VRAMCNT %08x %08x BG0CNT %04x BG0 ofs %04x,%04x | nonzero words: BG %d OBJ %d, visible OAM %d, palette %d",
                 io_read(0x04000240, 4), io_read(0x04000244, 4), io_read(0x04000008, 2), io_read(0x04000010, 2),
                 io_read(0x04000012, 2), bg, obj, oam, pal);
    }
}

// The game function whose native code contains `pc` (nearest start below it).
const PortFunc *native_owner(u32 pc) {
    const PortFunc *best = 0;
    for (int i = 0; i < port_func_count; ++i) {
        u32 n = (u32)(uintptr_t)port_funcs[i].native;
        if (n && n <= pc && (!best || n > (u32)(uintptr_t)best->native)) best = &port_funcs[i];
    }
    return best;
}

#include <dbghelp.h>
// The function containing a native address, from the PDB (all game and
// library functions are public symbols there).
static int describe(u32 pc, char *out, size_t n) {
    static int ready;
    if (!ready) {
        char dir[MAX_PATH];
        GetModuleFileNameA(0, dir, MAX_PATH);
        char *slash = strrchr(dir, 92);
        if (slash) *slash = 0;
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_LOAD_ANYTHING);
        if (!SymInitialize(GetCurrentProcess(), dir, TRUE)) fprintf(stderr, "SymInitialize failed %lu%c", GetLastError(), 10);
        ready = 1;
    }
    char buf[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO *s = (SYMBOL_INFO *)buf;
    memset(buf, 0, sizeof buf);
    s->SizeOfStruct = sizeof(SYMBOL_INFO);
    s->MaxNameLen = 255;
    DWORD64 disp = 0;
    if (!SymFromAddr(GetCurrentProcess(), pc, &disp, s)) { snprintf(out, n, "(sym error %lu)", GetLastError()); return 0; }
    snprintf(out, n, "%s+%llx", s->Name, (unsigned long long)disp);
    return 1;
}

void port_backtrace(u32 esp) {
    u32 *sp = (u32 *)(uintptr_t)esp;
    int shown = 0;
    for (int i = 0; i < 4096 && shown < 14; ++i) {
        MEMORY_BASIC_INFORMATION mb;
        if (!VirtualQuery(sp + i, &mb, sizeof mb) || mb.State != MEM_COMMIT || (mb.Protect & (PAGE_NOACCESS | PAGE_GUARD))) break;
        u32 v = sp[i];
        char name[300];
        if (v > 0x00401000 && v < 0x01ff8000 && describe(v, name, sizeof name)) {
            fprintf(stderr, "  from %s\n", name);
            ++shown;
        }
    }
}

static LONG CALLBACK crash(EXCEPTION_POINTERS *e) {
    DWORD code = e->ExceptionRecord->ExceptionCode;
    if ((code & 0xf0000000u) != 0xc0000000u) return EXCEPTION_CONTINUE_SEARCH;
    u32 pc = e->ContextRecord->Eip;
    static int depth;
    fprintf(stderr, "exception %08lx at %08x address %08lx esp %08lx\n", code, pc,
            (unsigned long)e->ExceptionRecord->ExceptionInformation[1], e->ContextRecord->Esp);
    if (depth++) ExitProcess(4);
    char name[300] = "?";
    describe(pc, name, sizeof name);
    fprintf(stderr, "crash %08lx at %08x %s, address %08lx\n", code, pc, name,
            (unsigned long)e->ExceptionRecord->ExceptionInformation[1]);
    port_backtrace(e->ContextRecord->Esp);
    fflush(stderr);
    ExitProcess(3);
    return EXCEPTION_CONTINUE_SEARCH;
}

static int describe(u32 pc, char *out, size_t n);
void port_backtrace(u32 esp);

// If no frame finishes for a few seconds, report where the CPU is spinning.
static HANDLE main_thread;
static DWORD WINAPI watchdog(void *unused) {
    (void)unused;
    u64 last = ~0ull;
    for (;;) {
        Sleep(3000);
        if (watchdog_frames != last) { last = watchdog_frames; continue; }
        SuspendThread(main_thread);
        CONTEXT c;
        memset(&c, 0, sizeof c);
        c.ContextFlags = CONTEXT_FULL;
        GetThreadContext(main_thread, &c);
        char name[300] = "?";
        describe(c.Eip, name, sizeof name);
        fprintf(stderr, "stuck at %08lx %s (frame %llu)\n", c.Eip, name, (unsigned long long)watchdog_frames);
        port_backtrace(c.Esp);
        u32 info = SYM_OSi_ThreadInfo;
        fprintf(stderr, "threads: current %08x reschedule %u irqdepth %u | cpsr %02x irqmode %d IME %u IE %08x IF %08x injected %d\n",
                DS32(info + 4), DS16(info), DS16(info + 2), os_cpsr & 0xff, os_irq_mode, io_ime, io_ie, io_if, os_irq_injected);
        for (u32 t = DS32(info + 8), n = 0; t && n < 20; t = DS32(t + 0x68), ++n)
            fprintf(stderr, "  thread %08x id %u state %u prio %u\n", t, DS32(t + 0x6c), DS32(t + 0x64), DS32(t + 0x70));
        ResumeThread(main_thread);
        last = ~0ull - 1;
    }
    return 0;
}

// Interrupts while the CPU is busy: the DS takes an IRQ between any two
// instructions, and game code can spin waiting for one (TP_WaitBusy waits
// for the touch panel's reply). Every millisecond this thread checks for a
// pending interrupt the CPU would take; if the game thread is in compiled
// game code (not the runtime, the interpreter or the OS), it is redirected
// into irq_inject_entry, which saves its state, dispatches, and resumes it.
extern volatile int os_irq_injected;
extern int os_irq_mode;
void irq_inject_entry(void);
static u32 game_code_lo, game_code_hi;
static DWORD WINAPI preempt(void *unused) {
    (void)unused;
    for (;;) {
        Sleep(1);
        if (os_irq_injected || os_irq_mode || (os_cpsr & 0x80) || !io_ime || !(io_ie & io_if)) continue;
        SuspendThread(main_thread);
        CONTEXT c;
        memset(&c, 0, sizeof c);
        c.ContextFlags = CONTEXT_FULL;
        if (GetThreadContext(main_thread, &c) && !(c.EFlags & 0x100) && c.Eip >= game_code_lo && c.Eip < game_code_hi &&
            !os_irq_mode && !(os_cpsr & 0x80) && io_ime && (io_ie & io_if)) {
            os_irq_injected = 1;
            c.Esp -= 4;
            *(u32 *)(uintptr_t)c.Esp = c.Eip;
            c.Eip = (u32)(uintptr_t)irq_inject_entry;
            SetThreadContext(main_thread, &c);
        }
        ResumeThread(main_thread);
    }
    return 0;
}

int main(int argc, char **argv) {
    setvbuf(stderr, 0, _IONBF, 0);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &main_thread, 0, FALSE, DUPLICATE_SAME_ACCESS);
    CreateThread(0, 0, watchdog, 0, 0, 0);
    AddVectoredExceptionHandler(0, crash);
    ULONG guarantee = 64 * 1024;
    SetThreadStackGuarantee(&guarantee);
    const char *rom_path = "orig/usa/game.nds";
    int frames = -1;
    const char *dump = 0;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--frames") && i + 1 < argc) frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--dump") && i + 1 < argc) dump = argv[++i];
        else if (!strcmp(argv[i], "-v")) port_verbose = 1;
        else if (!strcmp(argv[i], "-vv")) port_verbose = 2;
        else rom_path = argv[i];
    }
    port_rom_path = rom_path;
    if (!card_load(rom_path)) { fprintf(stderr, "cannot read %s\n", rom_path); return 1; }
    port_log("boot: rom %u bytes", rom_size);
    void card_init_nand(void);
    card_init_nand();
    shadow = (u8 *)calloc(SHADOW_SIZE, 1);
    shadow_mark = (u8 *)calloc(SHADOW_SIZE / 4, 1);
    boot_load();
    port_log("boot: ARM9 loaded");
    port_install_module(MOD_MAIN);
    port_install_module(MOD_ITCM);
    port_install_module(MOD_DTCM);
    if (getenv("WWDIY_PEEK")) {
        u32 a = (u32)strtoul(getenv("WWDIY_PEEK"), 0, 16);
        u8 *b = (u8 *)(uintptr_t)a;
        const PortFunc *f = port_find(a);
        port_log("peek %08x: %02x %02x %02x %02x %02x -> %08x; table %s kind %d native %p", a, b[0], b[1], b[2], b[3], b[4],
                 (u32)(a + 5 + *(s32 *)(b + 1)), f ? f->name : "-", f ? f->kind : -1, f ? f->native : 0);
    }
    io_init();
    arm7_init();
    game_code_lo = ~0u;
    for (int i = 0; i < port_func_count; ++i)
        if (port_funcs[i].kind == FN_NATIVE) {
            u32 n = (u32)(uintptr_t)port_funcs[i].native;
            if (n < game_code_lo) game_code_lo = n;
            if (n > game_code_hi) game_code_hi = n;
        }
    game_code_hi += 0x1000;
    if (!getenv("WWDIY_NOPREEMPT")) CreateThread(0, 0, preempt, 0, 0, 0);
    host_fiber = ConvertThreadToFiber(0);
    halted_fiber = CreateFiberEx(64 * 1024, 16 * 1024 * 1024, 0, game_main, 0);
    timeBeginPeriod(1);
    if (frames < 0) {
        WNDCLASSA wc = {0};
        wc.lpfnWndProc = wndproc;
        wc.hInstance = GetModuleHandleA(0);
        wc.lpszClassName = "wwdiy";
        wc.hCursor = LoadCursor(0, IDC_ARROW);
        RegisterClassA(&wc);
        RECT r = {0, 0, 256 * SCALE, 384 * SCALE};
        DWORD style = (WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME) | WS_VISIBLE;
        AdjustWindowRect(&r, style, FALSE);
        window = CreateWindowA("wwdiy", "WarioWare: D.I.Y. (native)", style, CW_USEDEFAULT, CW_USEDEFAULT,
                               r.right - r.left, r.bottom - r.top, 0, 0, wc.hInstance, 0);
    }
    // First run: the CPU starts at the game's entry.
    SwitchToFiber(halted_fiber);
    LARGE_INTEGER freq, last, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    for (u64 n = 0; frames < 0 || (s64)n < frames; ++n) {
        if (window) {
            MSG msg;
            while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) return 0;
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        run_frame();
        if (window) {
            InvalidateRect(window, 0, FALSE);
            // Pace to 59.83 Hz.
            for (;;) {
                QueryPerformanceCounter(&now);
                double dt = (double)(now.QuadPart - last.QuadPart) / freq.QuadPart;
                if (dt >= 1.0 / 59.8261) break;
                if (1.0 / 59.8261 - dt > 0.002) Sleep(1);
            }
            last = now;
        }
    }
    if (dump) dump_bmp(dump);
    return 0;
}
