// Native versions of routines that are assembly on the DS: BIOS calls, the
// SDK's memory copy/fill and cache routines, and the compiler's integer
// division. Each HLE_FN(name) replaces the routine of that name.
#include <string.h>
#include "ds.h"

#define HLE_FN(name) hle_##name
void hle_OS_Halt(void);

// ---- CodeWarrior runtime: integer division and 64-bit helpers ----
u64 HLE_FN(_s32_div_f)(s32 n, s32 d) {
    s32 q, r;
    if (d == 0) { q = n < 0 ? 1 : -1; r = n; }  // what the retail routine leaves (sign only)
    else if (n == (s32)0x80000000 && d == -1) { q = n; r = 0; }
    else { q = n / d; r = n % d; }
    return (u64)(u32)r << 32 | (u32)q;
}
u64 HLE_FN(RuntimeU32Div)(u32 n, u32 d) {
    u32 q = d ? n / d : 0xffffffffu, r = d ? n % d : n;
    return (u64)r << 32 | q;
}
u64 HLE_FN(Mul64)(u64 a, u64 b) { return a * b; }
u64 HLE_FN(UnsignedLongLongDivide)(u64 a, u64 b) { return b ? a / b : 0; }
s64 HLE_FN(RuntimeLongLongMod)(s64 a, s64 b) { return b ? a % b : a; }

// ---- MI memory routines (assembly in the SDK) ----
void HLE_FN(MIi_CpuClear16)(u16 data, void *dst, u32 size) { u16 *d = dst; for (u32 i = 0; i < size / 2; ++i) d[i] = data; }
void HLE_FN(MIi_CpuCopy16)(const void *src, void *dst, u32 size) { memmove(dst, src, size & ~1u); }
void HLE_FN(MIi_CpuClear32)(u32 data, void *dst, u32 size) { u32 *d = dst; for (u32 i = 0; i < size / 4; ++i) d[i] = data; }
void HLE_FN(MIi_CpuCopy32)(const void *src, void *dst, u32 size) { memmove(dst, src, size & ~3u); }
void HLE_FN(MIi_CpuClearFast)(u32 data, void *dst, u32 size) { HLE_FN(MIi_CpuClear32)(data, dst, size); }
void HLE_FN(MIi_CpuCopyFast)(const void *src, void *dst, u32 size) { memmove(dst, src, size & ~3u); }
void HLE_FN(MI_CpuFill8)(void *dst, u8 data, u32 size) { memset(dst, data, size); }
void HLE_FN(MI_CpuCopy8)(const void *src, void *dst, u32 size) { memmove(dst, src, size); }

// LZ77 as the SDK reads it: type 0x10, or the extended 0x11 format with
// longer runs (MI_UncompressLZ8 accepts both).
static void lz10(const u8 *src, u8 *dst) {
    int ex = src[0] == 0x11;
    u32 size = src[1] | src[2] << 8 | src[3] << 16, out = 0;
    src += 4;
    while (out < size) {
        u8 flags = *src++;
        for (int b = 0; b < 8 && out < size; ++b) {
            if (flags & (0x80 >> b)) {
                u32 len, disp;
                if (!ex) { len = (src[0] >> 4) + 3; disp = ((src[0] & 15) << 8 | src[1]) + 1; src += 2; }
                else if ((src[0] >> 4) == 0) { len = ((src[0] & 15) << 4 | src[1] >> 4) + 0x11; disp = ((src[1] & 15) << 8 | src[2]) + 1; src += 3; }
                else if ((src[0] >> 4) == 1) { len = ((src[0] & 15) << 12 | src[1] << 4 | src[2] >> 4) + 0x111; disp = ((src[2] & 15) << 8 | src[3]) + 1; src += 4; }
                else { len = (src[0] >> 4) + 1; disp = ((src[0] & 15) << 8 | src[1]) + 1; src += 2; }
                while (len-- && out < size) { dst[out] = dst[out - disp]; ++out; }
            } else {
                dst[out++] = *src++;
            }
        }
    }
}
void HLE_FN(MI_UncompressLZ8)(const void *src, void *dst) { lz10(src, dst); }

// ---- caches and CP15: nothing to do natively ----
void HLE_FN(DC_FlushAll)(void) {}
void HLE_FN(DC_InvalidateRange)(void *p, u32 n) { (void)p; (void)n; }
void HLE_FN(DC_StoreRange)(void *p, u32 n) { (void)p; (void)n; }
void HLE_FN(DC_FlushRange)(void *p, u32 n) { (void)p; (void)n; }
void HLE_FN(DC_WaitWriteBufferEmpty)(void) {}
void HLE_FN(IC_InvalidateAll)(void) {}
void HLE_FN(IC_InvalidateRange)(void *p, u32 n) { (void)p; (void)n; }
u32 HLE_FN(OS_GetDTCMAddress)(void) { return 0x027e0000; }
void HLE_FN(OSi_WaitVCount0)(void) {}

// ---- BIOS (SVC) ----
void HLE_FN(WaitByLoop)(s32 n) { emu_cycles += (u64)n * 4; }
u32 HLE_FN(IsDebugger)(void) { return 0; }
s32 HLE_FN(Div)(s32 n, s32 d) { return d ? n / d : 0; }
s32 HLE_FN(Mod)(s32 n, s32 d) { return d ? n % d : n; }
u32 HLE_FN(Sqrt)(u32 v) {
    u32 r = 0, bit = 1u << 30;
    while (bit > v) bit >>= 2;
    while (bit) {
        if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
        bit >>= 2;
    }
    return (u16)r;
}
void HLE_FN(CpuSet)(const void *src, void *dst, u32 control) {
    u32 n = control & 0x1fffff;
    int fill = control >> 24 & 1;
    if (control >> 26 & 1) {
        const u32 *s = src; u32 *d = dst;
        for (u32 i = 0; i < n; ++i) d[i] = fill ? s[0] : s[i];
    } else {
        const u16 *s = src; u16 *d = dst;
        for (u32 i = 0; i < n; ++i) d[i] = fill ? s[0] : s[i];
    }
}
void HLE_FN(CpuFastSet)(const void *src, void *dst, u32 control) { HLE_FN(CpuSet)(src, dst, control | 1u << 26); }
u32 HLE_FN(GetCRC16)(u32 crc, const void *data, u32 size) {
    static const u16 val[8] = {0xc0c1, 0xc181, 0xc301, 0xc601, 0xcc01, 0xd801, 0xf001, 0xa001};
    const u8 *p = data;
    for (u32 i = 0; i < size; ++i) {
        crc ^= p[i];
        for (int j = 0; j < 8; ++j) {
            int carry = crc & 1;
            crc >>= 1;
            if (carry) crc ^= (u32)val[j] << (7 - j);
        }
    }
    return (u16)crc;
}
void HLE_FN(LZ77UnCompReadNormalWrite8bit)(const void *src, void *dst) { lz10(src, dst); }
void HLE_FN(RLUnCompReadNormalWrite8bit)(const u8 *src, u8 *dst) {
    u32 size = src[1] | src[2] << 8 | src[3] << 16, out = 0;
    src += 4;
    while (out < size) {
        u8 f = *src++;
        if (f & 0x80) { u32 n = (f & 0x7f) + 3; u8 v = *src++; while (n-- && out < size) dst[out++] = v; }
        else { u32 n = (f & 0x7f) + 1; while (n-- && out < size) dst[out++] = *src++; }
    }
}
void HLE_FN(BitUnPack)(const u8 *src, u32 *dst, const u8 *param) {
    u16 len = param[0] | param[1] << 8;
    u8 sbits = param[2], dbits = param[3];
    u32 off = param[4] | param[5] << 8 | param[6] << 16 | (u32)param[7] << 24;
    int zero_too = off >> 31;
    off &= 0x7fffffff;
    u32 acc = 0, accbits = 0;
    for (u32 i = 0; i < len; ++i) {
        u8 b = src[i];
        for (u32 k = 0; k < 8; k += sbits) {
            u32 v = (b >> k) & ((1u << sbits) - 1);
            if (v || zero_too) v += off;
            acc |= v << accbits;
            accbits += dbits;
            if (accbits >= 32) { *dst++ = acc; acc = 0; accbits = 0; }
        }
    }
}
// VBlankIntrWait / IntrWait: sleep until the interrupt's check bit is set.
void HLE_FN(IntrWait)(u32 clear, u32 mask) {
    volatile u32 *check = (volatile u32 *)(uintptr_t)0x027e3ff8;
    if (clear) *check &= ~mask;
    while (!(*check & mask)) hle_OS_Halt();
    *check &= ~mask;
}
void HLE_FN(VBlankIntrWait)(void) { HLE_FN(IntrWait)(1, 1); }
void HLE_FN(Halt)(void) { hle_OS_Halt(); }
void HLE_FN(SoftReset)(void) { port_fatal("the game asked for a soft reset"); }

// SWI from interpreted code: the same services by number.
void bios_swi(int n, u32 *r) {
    switch (n) {
    case 0x03: HLE_FN(WaitByLoop)((s32)r[0]); break;
    case 0x04: HLE_FN(IntrWait)(r[0], r[1]); break;
    case 0x05: HLE_FN(VBlankIntrWait)(); break;
    case 0x06: hle_OS_Halt(); break;
    case 0x09: { s32 a = (s32)r[0], b = (s32)r[1]; r[0] = b ? (u32)(a / b) : 0; r[1] = b ? (u32)(a % b) : (u32)a; r[3] = (u32)(r[0] < 0x80000000u ? r[0] : -r[0]); break; }
    case 0x0b: HLE_FN(CpuSet)(DSPTR(r[0]), DSPTR(r[1]), r[2]); break;
    case 0x0c: HLE_FN(CpuFastSet)(DSPTR(r[0]), DSPTR(r[1]), r[2]); break;
    case 0x0d: r[0] = HLE_FN(Sqrt)(r[0]); break;
    case 0x0e: r[0] = HLE_FN(GetCRC16)(r[0], DSPTR(r[1]), r[2]); break;
    case 0x0f: r[0] = 0; break;
    case 0x10: HLE_FN(BitUnPack)(DSPTR(r[0]), DSPTR(r[1]), DSPTR(r[2])); break;
    case 0x11: lz10(DSPTR(r[0]), DSPTR(r[1])); break;
    case 0x14: HLE_FN(RLUnCompReadNormalWrite8bit)(DSPTR(r[0]), DSPTR(r[1])); break;
    default: port_fatal("unsupported SWI %02x", n);
    }
}
