// WarioWare: D.I.Y., natively. Boots the game's ARM9 code from the ROM the
// way the DS does, then runs the "hardware" on this (host) fiber: display
// timing, interrupts, the sound CPU and the screen.
//
//   wwdiy.exe [rom.nds]
#include <windows.h>
#include <shellapi.h>
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ds.h"
#include "port_symbols.h"

int port_verbose;
void port_backtrace(u32 esp);
int describe(u32 pc, char *out, size_t n);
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

// WWDIY_INTERP="4,0x021deaa4": run these modules (small numbers) or
// functions (addresses) in the interpreter, to compare against native code.
int port_is_interp(const PortFunc *f) {
    if (f->kind == FN_INTERP) return 1;
    static char *spec;
    static int loaded_spec = -1;
    if (loaded_spec < 0) {
        const char *s = getenv("WWDIY_INTERP");
        loaded_spec = s != 0;
        if (s) {
            spec = (char *)malloc(strlen(s) + 3);
            sprintf(spec, ",%s,", s);
        }
    }
    if (!loaded_spec || f->kind != FN_NATIVE) return 0;
    // Ranges: r<lo>-<hi> (hex DS addresses), e.g. r02000000-02050000.
    for (const char *r = strstr(spec, ",r"); r; r = strstr(r + 1, ",r")) {
        unsigned lo = 0, hi = 0;
        if (sscanf(r + 2, "%x-%x", &lo, &hi) == 2 && f->addr >= lo && f->addr < hi) return 1;
    }
    char key[32];
    snprintf(key, sizeof key, ",%d,", f->module);
    if (strstr(spec, key)) return 1;
    snprintf(key, sizeof key, ",0x%08x,", f->addr);
    return strstr(spec, key) != 0;
}

// Replacements of game functions by port-only code (mods.c), per module:
// a hook applies while its module is loaded.
#define MAX_HOOKS 32
static struct { int module; u32 addr; void *fn; } hooks[MAX_HOOKS];
static int hook_count;

void *port_native(u32 addr) {
    if (addr < 0x01ff8000 || addr >= 0x02800000) return DSPTR(addr);  // a native pointer
    for (int i = 0; i < hook_count; ++i)
        if (hooks[i].addr == addr && loaded[hooks[i].module]) return hooks[i].fn;
    const PortFunc *f = port_find(addr);
    if (f && !port_is_interp(f)) return f->native;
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

// Sends every call of the native function at `addr` in `module` to `fn`:
// calls from native code through its trampoline, calls from the
// interpreter through port_native. Returns the original native code (for
// `fn` to call), or 0 when the function is missing or not native. Call it
// after the module's trampolines are installed (they would overwrite it).
void *port_hook(int module, u32 addr, void *fn) {
    const PortFunc *f = port_find(addr);
    if (!f || f->module != module || f->thumb || f->size < 5 || port_is_interp(f)) return 0;
    int i = 0;
    while (i < hook_count && !(hooks[i].module == module && hooks[i].addr == addr)) ++i;
    if (i == hook_count) {
        if (hook_count == MAX_HOOKS) return 0;
        ++hook_count;
    }
    hooks[i].module = module;
    hooks[i].addr = addr;
    hooks[i].fn = fn;
    patch(addr, 0xe9, fn);
    return f->native;
}

void port_install_module(int module) {
    loaded[module] = 1;
    // Fresh code was loaded: forget any old shadow over its whole span
    // (another overlay may have had trampolines among this one's data).
    u32 lo = ~0u, hi = 0;
    for (int i = 0; i < port_func_count; ++i) {
        const PortFunc *f = &port_funcs[i];
        if (f->module != module) continue;
        if (f->addr < lo) lo = f->addr;
        if (f->addr + f->size > hi) hi = f->addr + f->size;
    }
    if (module >= MOD_OVERLAY && lo < hi && lo - SHADOW_BASE < SHADOW_SIZE && hi - SHADOW_BASE <= SHADOW_SIZE)
        memset(shadow_mark + ((lo - SHADOW_BASE) >> 2), 0, ((hi - lo) >> 2) + 2);
    for (int i = 0; i < port_func_count; ++i) {
        const PortFunc *f = &port_funcs[i];
        if (f->module != module) continue;
        u32 at = f->addr | f->thumb;
        if (f->size < 5 && !f->thumb) {  // every such function is `bx lr`: no room for a jump
            u32 o = at - SHADOW_BASE;
            if (!shadow_mark[o >> 2]) { *(u32 *)(shadow + (o & ~3u)) = DS32(at & ~3u); shadow_mark[o >> 2] = 1; }
            DS8(at) = 0xc3;
        } else if (port_is_interp(f)) patch(at, 0xe8, (void *)interp_thunk);  // call: thunk sees the address
        else patch(at, 0xe9, f->native);                                 // jmp
    }
    install_entries(module);
}

void port_unload_module(int module) {
    loaded[module] = 0;
    // Its code is about to be replaced (overlays share addresses): the
    // original bytes saved under its trampolines no longer apply.
    for (int i = 0; i < port_func_count; ++i) {
        const PortFunc *f = &port_funcs[i];
        if (f->module != module) continue;
        u32 o = f->addr - SHADOW_BASE;
        if (o < SHADOW_SIZE) memset(shadow_mark + (o >> 2), 0, 3);
    }
}

static void *(*alloc_native)(u32, u32, u32, u32);
static void (*free_native)(u32, u32, u32, u32);
// Outstanding allocations (debugging leaks): pointer, size, caller.
static struct { u32 p, size, caller; } live[8192];
static int live_n;
static u64 live_bytes;
void alloc_report(void) {
    port_log("heap debug: %d blocks, %llu bytes outstanding", live_n, (unsigned long long)live_bytes);
    // Totals per caller, largest first (simple selection).
    static u32 callers[256], totals[256];
    int nc = 0;
    for (int i = 0; i < live_n; ++i) {
        int k = 0;
        while (k < nc && callers[k] != live[i].caller) ++k;
        if (k == nc && nc < 256) { callers[nc] = live[i].caller; totals[nc++] = 0; }
        if (k < nc) totals[k] += live[i].size;
    }
    for (int r = 0; r < 6; ++r) {
        int best = -1;
        for (int k = 0; k < nc; ++k) if (totals[k] && (best < 0 || totals[k] > totals[best])) best = k;
        if (best < 0) break;
        char name[300] = "?";
        describe(callers[best], name, sizeof name);
        port_log("   %8u bytes from %s", totals[best], name);
        totals[best] = 0;
    }
}
static void free_debug(u32 p, u32 b, u32 c, u32 d) {
    for (int i = 0; i < live_n; ++i)
        if (live[i].p == p) { live_bytes -= live[i].size; live[i] = live[--live_n]; break; }
    free_native(p, b, c, d);
}
static void *alloc_debug(u32 size, u32 b, u32 c, u32 d) {
    void *p = alloc_native(size, b, c, d);
    if (p && live_n < 8192) {
        live[live_n].p = (u32)(uintptr_t)p;
        live[live_n].size = size;
        live[live_n].caller = (u32)(uintptr_t)__builtin_return_address(0);
        ++live_n;
        live_bytes += size;
    }
    if (!p) {
        port_log("allocation of %u bytes (%x) failed", size, b);
        port_backtrace((u32)(uintptr_t)__builtin_frame_address(0));
    }
    return p;
}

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

// Host requests handled between frames, while the game is halted.
static char pending_midi[1024];
static int pending_snapshot, pending_export;
#define MAX_DROPS 32
static char pending_drops[MAX_DROPS][MAX_PATH];
static int pending_drop_count;
static int pending_keys[16];
static int pending_key_count;
static char status_text[300];
static double status_until;
int midi_import(const char *path, char *msg, size_t msgn);
int mio_import(const char *path, char *msg, size_t msgn);
int mio_export(char *msg, size_t msgn);
int image_import(const char *path, char *msg, size_t msgn);
void snapshot_write(const char *dir, const u32 *top, const u32 *bottom);

// Shows a message in the window title for 8 seconds.
void port_status(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(status_text, sizeof status_text, fmt, ap);
    va_end(ap);
    port_log("status: %s", status_text);
    LARGE_INTEGER t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    status_until = (double)t.QuadPart / f.QuadPart + 8.0;
}

static int has_extension(const char *path, const char *list) {
    const char *dot = strrchr(path, '.');
    if (!dot || strchr(dot, '\\') || strchr(dot, '/')) return 0;
    char ext[16];
    snprintf(ext, sizeof ext, ",%s,", dot + 1);
    for (char *c = ext; *c; ++c) *c = (char)tolower((unsigned char)*c);
    return strstr(list, ext) != 0;
}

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
        if (wp == VK_F9 && m == WM_KEYDOWN) pending_snapshot = 1;
        if (wp == VK_F7 && m == WM_KEYDOWN) pending_export = 1;
        // Keys the port's own features use (mods.c): P, -, =.
        if (m == WM_KEYDOWN && !(lp & (1 << 30)) && pending_key_count < 16 &&
            (wp == 'P' || wp == VK_OEM_MINUS || wp == VK_OEM_PLUS || wp == VK_SUBTRACT || wp == VK_ADD))
            pending_keys[pending_key_count++] = (int)wp;
        return 0;
    case WM_DROPFILES: {
        // MIDI files go to the music editor, .mio files to the shelves,
        // pictures to the graphics editor.
        HDROP drop = (HDROP)wp;
        UINT n = DragQueryFileA(drop, 0xffffffff, 0, 0);
        for (UINT i = 0; i < n; ++i) {
            char path[MAX_PATH];
            if (!DragQueryFileA(drop, i, path, sizeof path)) continue;
            if (has_extension(path, ",mid,midi,")) snprintf(pending_midi, sizeof pending_midi, "%s", path);
            else if (pending_drop_count < MAX_DROPS) snprintf(pending_drops[pending_drop_count++], MAX_PATH, "%s", path);
        }
        DragFinish(drop);
        return 0;
    }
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

// Scripted input for headless runs, one event per line:
//   <frame> tap <x> <y> [frames]     touch the lower screen
//   <frame> key <A|B|X|Y|L|R|START|SELECT|UP|DOWN|LEFT|RIGHT> [frames]
//   <frame> shot                     save a screenshot (--shots prefix)
//   <frame> drop <path>              drop a file on the window
//   <frame> hostkey <P|MINUS|PLUS|F7> press a key the port handles itself
typedef struct { u64 frame; int kind, x, y, len; u16 key; char path[MAX_PATH]; } Event;
static Event script[512];
static int script_count;
static const char *shot_prefix;
static void dump_bmp(const char *path);

static void load_script(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) port_fatal("cannot read script %s", path);
    char line[256];
    static const char *names[] = {"A", "B", "SELECT", "START", "RIGHT", "LEFT", "UP", "DOWN", "R", "L", "X", "Y"};
    while (fgets(line, sizeof line, f) && script_count < 512) {
        Event e = {0};
        char what[32] = "", arg[32] = "";
        unsigned long long fr;
        if (sscanf(line, "%llu %31s", &fr, what) < 2) continue;
        e.frame = fr;
        e.len = 4;
        if (!strcmp(what, "tap")) { e.kind = 1; sscanf(line, "%*u %*s %d %d %d", &e.x, &e.y, &e.len); }
        else if (!strcmp(what, "key")) {
            e.kind = 2;
            sscanf(line, "%*u %*s %31s %d", arg, &e.len);
            for (int i = 0; i < 12; ++i) if (!strcmp(arg, names[i])) e.key = (u16)(1u << i);
        } else if (!strcmp(what, "shot")) e.kind = 3;
        else if (!strcmp(what, "drop")) {
            e.kind = 4;
            const char *s = strstr(line, "drop") + 4;
            while (*s == ' ') ++s;
            snprintf(e.path, sizeof e.path, "%s", s);
            e.path[strcspn(e.path, "\r\n")] = 0;
        } else if (!strcmp(what, "hostkey")) {
            e.kind = 5;
            sscanf(line, "%*u %*s %31s", arg);
            e.key = !strcmp(arg, "MINUS") ? VK_OEM_MINUS : !strcmp(arg, "PLUS") ? VK_OEM_PLUS : !strcmp(arg, "F7") ? VK_F7 : (u16)arg[0];
        }
        script[script_count++] = e;
    }
    fclose(f);
}

static void run_script(u64 n) {
    for (int i = 0; i < script_count; ++i) {
        Event *e = &script[i];
        if (e->kind == 1) {
            if (n == e->frame) { host_touch = 1; host_touch_x = e->x; host_touch_y = e->y; }
            if (n == e->frame + (u64)e->len) host_touch = 0;
        } else if (e->kind == 2) {
            if (n == e->frame) host_keys |= e->key;
            if (n == e->frame + (u64)e->len) host_keys &= ~e->key;
        } else if (e->kind == 3 && n == e->frame && shot_prefix) {
            char path[512];
            snprintf(path, sizeof path, "%s%06llu.bmp", shot_prefix, (unsigned long long)n);
            dump_bmp(path);
        } else if (e->kind == 4 && n == e->frame) {
            if (has_extension(e->path, ",mid,midi,")) snprintf(pending_midi, sizeof pending_midi, "%s", e->path);
            else if (pending_drop_count < MAX_DROPS) snprintf(pending_drops[pending_drop_count++], MAX_PATH, "%s", e->path);
        } else if (e->kind == 5 && n == e->frame) {
            if (e->key == VK_F7) pending_export = 1;
            else if (pending_key_count < 16) pending_keys[pending_key_count++] = e->key;
        }
    }
}

// Run the hardware for one frame, giving the CPU back whenever an interrupt
// it can take is pending.
u64 frame_count;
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
        static int lo = -1, hi;
        extern int arm_calltrace_on;
        void arm_calltrace_dump(void);
        if (lo == -1) { lo = -2; const char *c = getenv("WWDIY_CALLTRACE"); if (c) sscanf(c, "%d-%d", &lo, &hi); }
        if ((int)frame_count == lo) arm_calltrace_on = 1;
        if ((int)frame_count == hi) { arm_calltrace_on = 0; arm_calltrace_dump(); }
    }
    {
        // WWDIY_EFFECT=frame:effect[,...]: start a microgame screen effect
        // (0 flash, 1 shake, 2 confetti, 3 freeze) on the running scene,
        // through the game's own StartMicrogameSceneEffect.
        static const char *spec = (const char *)1;
        if (spec == (const char *)1) spec = getenv("WWDIY_EFFECT");
        for (const char *p = spec; p && *p;) {
            unsigned f = 0, e = 0;
            if (sscanf(p, "%u:%u", &f, &e) == 2 && f == frame_count) {
                u32 scene = 0;
                for (u32 a = 0x02240000; a < 0x023e0000; a += 4)  // the heap
                    if (DS32(a) == 0x020c0ea0u) { scene = a; break; }
                port_log("effect %u on scene %08x at frame %u", e, scene, f);
                if (scene) ((void (*)(u32, u32, u32))port_native(0x02033f84))(scene, e, 60);
            }
            p = strchr(p, ',');
            if (p) ++p;
        }
    }
    if (getenv("WWDIY_ALLOCDEBUG") && frame_count % 300 == 0) { void alloc_report(void); alloc_report(); }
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
        port_log("  A: DISPCNT %08x BG %04x %04x %04x %04x BLD %04x %04x %04x | B: DISPCNT %08x BG %04x %04x %04x %04x BLD %04x %04x %04x",
                 io_read(0x04000000, 4), io_read(0x04000008, 2), io_read(0x0400000a, 2), io_read(0x0400000c, 2), io_read(0x0400000e, 2),
                 io_read(0x04000050, 2), io_read(0x04000052, 2), io_read(0x04000054, 2),
                 io_read(0x04001000, 4), io_read(0x04001008, 2), io_read(0x0400100a, 2), io_read(0x0400100c, 2), io_read(0x0400100e, 2),
                 io_read(0x04001050, 2), io_read(0x04001052, 2), io_read(0x04001054, 2));
        if (getenv("WWDIY_OAM")) {
            for (int i = 0; i < 128; ++i) {
                u32 a = 0x07000000 + 8 * i;
                if ((DS16(a) & 0x300) == 0x200) continue;
                port_log("    oam %3d: %04x %04x %04x", i, DS16(a), DS16(a + 2), DS16(a + 4));
            }
        }
        port_log("  arenas lo: main %08x ex %08x itcm %08x dtcm %08x | hi: main %08x ex %08x itcm %08x dtcm %08x",
                 DS32(0x027ffda0), DS32(0x027ffda4), DS32(0x027ffda8), DS32(0x027ffdac),
                 DS32(0x027ffdc4), DS32(0x027ffdc8), DS32(0x027ffdcc), DS32(0x027ffdd0));
        {
            u32 tp = 0x021d6674, bufs = DS32(tp + 16), idx = DS16(tp + 12);
            port_log("  touch gate 021a2b3c: %02x %02x %02x %02x %02x %02x %02x %02x", DS8(0x021a2b3c), DS8(0x021a2b3d),
                     DS8(0x021a2b3e), DS8(0x021a2b3f), DS8(0x021a2b40), DS8(0x021a2b41), DS8(0x021a2b42), DS8(0x021a2b43));
            u32 tt = 0x020c97d8;
            port_log("  touch tracker: cur %d count %d latest %u,%u touch %u valid %u pressed %u released %u paused %u idle %d",
                     (s32)DS32(tt), (s32)DS32(tt + 4), DS16(tt + 0x808), DS16(tt + 0x80a), DS16(tt + 0x80c), DS16(tt + 0x80e),
                     DS8(tt + 0x810), DS8(tt + 0x811), DS8(tt + 0x812), (s32)DS32(tt + 0x818));
            port_log("  tp: state %u index %u bufs %08x size %u calib %u err %x cmd %x | latest %04x %04x %04x %04x | sys %08x",
                     DS16(tp + 50), idx, bufs, DS16(tp + 20), DS16(tp + 48), DS16(tp + 52), DS16(tp + 54),
                     bufs ? DS16(bufs + idx * 8) : 0, bufs ? DS16(bufs + idx * 8 + 2) : 0, bufs ? DS16(bufs + idx * 8 + 4) : 0,
                     bufs ? DS16(bufs + idx * 8 + 6) : 0, DS32(0x027fffaa));
        }
        { void os_dump_threads(void); os_dump_threads(); }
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
int describe(u32 pc, char *out, size_t n) {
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
    extern volatile u32 arm_current_pc;
    if (arm_current_pc) {
        const PortFunc *g = port_containing(arm_current_pc);
        fprintf(stderr, "  interpreter at %08x (%s +%x)\n", arm_current_pc, g ? g->name : "?", g ? arm_current_pc - g->addr : 0);
    }
    port_backtrace(e->ContextRecord->Esp);
    fflush(stderr);
    ExitProcess(3);
    return EXCEPTION_CONTINUE_SEARCH;
}

int describe(u32 pc, char *out, size_t n);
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
u32 game_code_lo_, game_code_hi_;
#define game_code_lo game_code_lo_
#define game_code_hi game_code_hi_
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

// The ROM when none is given: game.nds next to the executable, then any .nds
// there, then the repository's orig/usa/game.nds, then ask with a file dialog.
static const char *find_rom(void) {
    static char path[MAX_PATH];
    char dir[MAX_PATH];
    DWORD n = GetModuleFileNameA(0, dir, sizeof dir);
    while (n && dir[n - 1] != 0x5c && dir[n - 1] != '/') --n;
    dir[n] = 0;
    snprintf(path, sizeof path, "%sgame.nds", dir);
    if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) return path;
    WIN32_FIND_DATAA fd;
    snprintf(path, sizeof path, "%s*.nds", dir);
    HANDLE h = FindFirstFileA(path, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        FindClose(h);
        snprintf(path, sizeof path, "%s%s", dir, fd.cFileName);
        return path;
    }
    if (GetFileAttributesA("orig/usa/game.nds") != INVALID_FILE_ATTRIBUTES) return "orig/usa/game.nds";
    OPENFILENAMEA ofn;
    memset(&ofn, 0, sizeof ofn);
    path[0] = 0;
    ofn.lStructSize = sizeof ofn;
    ofn.lpstrFilter = "Nintendo DS ROM (*.nds)\0*.nds\0All files\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = sizeof path;
    ofn.lpstrTitle = "Choose your WarioWare: D.I.Y. (USA) ROM";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    return GetOpenFileNameA(&ofn) ? path : 0;
}

int main(int argc, char **argv) {
    setvbuf(stderr, 0, _IONBF, 0);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &main_thread, 0, FALSE, DUPLICATE_SAME_ACCESS);
    CreateThread(0, 0, watchdog, 0, 0, 0);
    AddVectoredExceptionHandler(0, crash);
    ULONG guarantee = 64 * 1024;
    SetThreadStackGuarantee(&guarantee);
    const char *rom_path = 0;
    int frames = -1;
    const char *dump = 0;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--frames") && i + 1 < argc) frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--dump") && i + 1 < argc) dump = argv[++i];
        else if (!strcmp(argv[i], "--script") && i + 1 < argc) load_script(argv[++i]);
        else if (!strcmp(argv[i], "--shots") && i + 1 < argc) shot_prefix = argv[++i];
        else if (!strcmp(argv[i], "-v")) port_verbose = 1;
        else if (!strcmp(argv[i], "-vv")) port_verbose = 2;
        else rom_path = argv[i];
    }
    if (!rom_path) rom_path = find_rom();
    if (!rom_path) return 1;
    port_rom_path = rom_path;
    if (!card_load(rom_path)) {
        char msg[MAX_PATH + 64];
        snprintf(msg, sizeof msg, "Cannot read %s", rom_path);
        fprintf(stderr, "%s\n", msg);
        MessageBoxA(0, msg, "WarioWare: D.I.Y.", MB_ICONERROR);
        return 1;
    }
    if (rom_size < 0x200 || memcmp(rom + 0xc, "UORE", 4)) {
        // The code is compiled from the USA cartridge: other versions differ.
        MessageBoxA(0, "This is not the USA version of WarioWare: D.I.Y. (game code UORE).\nThis build only runs the USA ROM.",
                    "WarioWare: D.I.Y.", MB_ICONERROR);
        return 1;
    }
    port_log("boot: rom %u bytes", rom_size);
    void card_init_nand(void);
    card_init_nand();
    shadow = (u8 *)calloc(SHADOW_SIZE, 1);
    shadow_mark = (u8 *)calloc(SHADOW_SIZE / 4, 1);
    boot_load();
    port_log("boot: ARM9 loaded");
    port_install_module(MOD_MAIN);
    if (getenv("WWDIY_ALLOCDEBUG")) {
        alloc_native = (void *(*)(u32, u32, u32, u32))port_find(0x02002730)->native;
        patch(0x02002730, 0xe9, (void *)alloc_debug);
        free_native = (void (*)(u32, u32, u32, u32))port_find(0x0200274c)->native;
        patch(0x0200274c, 0xe9, (void *)free_debug);
    }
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
        DragAcceptFiles(window, TRUE);
    }
    // First run: the CPU starts at the game's entry.
    SwitchToFiber(halted_fiber);
    LARGE_INTEGER freq, last, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    for (u64 n = 0; frames < 0 || (s64)n < frames; ++n) {
        run_script(n);
        if (window) {
            MSG msg;
            while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) return 0;
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        {
            extern unsigned card_page_reads;
            static int ft = -1;
            if (ft < 0) ft = getenv("WWDIY_FRAMETIME") != 0;
            LARGE_INTEGER a, b;
            extern unsigned io_fault_count, io_step_count, os_switch_count;
            unsigned reads = card_page_reads, faults = io_fault_count, steps = io_step_count, sw = os_switch_count;
            QueryPerformanceCounter(&a);
            run_frame();
            {
                // WWDIY_MIDI=frame:path imports a MIDI file at that frame (for scripted runs).
                static const char *mspec = (const char *)1;
                if (mspec == (const char *)1) mspec = getenv("WWDIY_MIDI");
                unsigned mf;
                if (mspec && sscanf(mspec, "%u:", &mf) == 1 && mf == n) snprintf(pending_midi, sizeof pending_midi, "%s", strchr(mspec, ':') + 1);
            }
            mods_frame();
            for (int k = 0; k < pending_key_count; ++k) mods_host_key(pending_keys[k]);
            pending_key_count = 0;
            if (pending_export) {
                char msg[600];
                int ok = mio_export(msg, sizeof msg);
                port_status("%s", msg);
                if (!ok && window) MessageBoxA(window, msg, "Export .mio", MB_ICONWARNING);
                pending_export = 0;
            }
            if (pending_drop_count) {
                // .mio files: one summary line; a picture: its own result.
                int imported = 0, refused = 0;
                char msg[600], last[600] = "", errors[1200] = "";
                for (int k = 0; k < pending_drop_count; ++k) {
                    const char *path = pending_drops[k];
                    int ok;
                    if (has_extension(path, ",mio,")) ok = mio_import(path, msg, sizeof msg);
                    else if (has_extension(path, ",png,jpg,jpeg,bmp,gif,")) ok = image_import(path, msg, sizeof msg);
                    else { ok = 0; snprintf(msg, sizeof msg, "%s: drop .mio files, pictures or MIDI files", path); }
                    port_log("drop: %s", msg);
                    if (ok) { ++imported; snprintf(last, sizeof last, "%s", msg); }
                    else {
                        ++refused;
                        if (strlen(errors) + strlen(msg) + 2 < sizeof errors) strcat(strcat(errors, msg), "\n");
                    }
                }
                if (imported == 1) port_status("%s", last);
                else if (imported) port_status("Imported %d files (re-open the shelf to see them)%s", imported, refused ? "; some were refused" : "");
                else port_status("%s", refused == 1 ? errors : "Nothing imported");
                if (refused && window) MessageBoxA(window, errors, "Import", MB_ICONWARNING);
                pending_drop_count = 0;
            }
            if (pending_midi[0] || pending_snapshot) {
                char dir[MAX_PATH];
                DWORD len = GetModuleFileNameA(0, dir, sizeof dir);
                while (len && dir[len - 1] != 0x5c && dir[len - 1] != '/') --len;
                dir[len] = 0;
                if (pending_snapshot) {
                    snapshot_write(dir, screen_top, screen_bottom);
                    snprintf(status_text, sizeof status_text, "snapshot saved next to wwdiy.exe");
                }
                if (pending_midi[0]) {
                    char msg[300];
                    int ok = midi_import(pending_midi, msg, sizeof msg);
                    port_log("midi import: %s", msg);
                    snprintf(status_text, sizeof status_text, "%s", ok ? msg : "MIDI import failed");
                    if (!ok && window) MessageBoxA(window, msg, "MIDI import", MB_ICONWARNING);
                }
                pending_midi[0] = 0;
                pending_snapshot = 0;
                LARGE_INTEGER t;
                QueryPerformanceCounter(&t);
                status_until = (double)t.QuadPart / freq.QuadPart + 8.0;
            }
            QueryPerformanceCounter(&b);
            if (window) {
                // FPS counter in the title: frames shown per second, and the
                // average and worst time the emulation took per frame.
                static LARGE_INTEGER since;
                static int shown;
                static double busy, worst;
                double ms = (b.QuadPart - a.QuadPart) * 1000.0 / freq.QuadPart;
                if (!since.QuadPart) since = b;
                ++shown;
                busy += ms;
                if (ms > worst) worst = ms;
                double secs = (double)(b.QuadPart - since.QuadPart) / freq.QuadPart;
                if (secs >= 1.0) {
                    char title[512];
                    snprintf(title, sizeof title, "WarioWare: D.I.Y. (native) - %.1f fps | frame %.1f ms avg, %.1f ms max | #%llu",
                             shown / secs, busy / shown, worst, (unsigned long long)n);
                    if (status_text[0] && (double)b.QuadPart / freq.QuadPart < status_until)
                        snprintf(title, sizeof title, "WarioWare: D.I.Y. (native) - %s", status_text);
                    SetWindowTextA(window, title);
                    since = b;
                    shown = 0;
                    busy = worst = 0;
                }
            }
            if (ft) port_log("frametime %llu %.2f ms reads %u faults %u steps %u switches %u", (unsigned long long)n, (b.QuadPart - a.QuadPart) * 1000.0 / freq.QuadPart, card_page_reads - reads, io_fault_count - faults, io_step_count - steps, os_switch_count - sw);
        }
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
    if (getenv("WWDIY_MEMDUMP")) {
        // VRAM windows, palettes, OAM and registers, for offline inspection.
        FILE *f = fopen(getenv("WWDIY_MEMDUMP"), "wb");
        if (f) {
            extern u8 io_shadow[];
            fwrite(DSPTR(0x06000000), 1, 0x80000, f);
            fwrite(DSPTR(0x06200000), 1, 0x20000, f);
            fwrite(DSPTR(0x06400000), 1, 0x40000, f);
            fwrite(DSPTR(0x06600000), 1, 0x20000, f);
            fwrite(DSPTR(0x05000000), 1, 0x800, f);
            fwrite(DSPTR(0x07000000), 1, 0x800, f);
            fwrite(io_shadow, 1, 0x2000, f);
            fwrite(DSPTR(0x02000000), 1, 0x400000, f);
            fclose(f);
        }
    }
    return 0;
}
