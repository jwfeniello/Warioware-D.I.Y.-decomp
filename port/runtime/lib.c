// Native versions of small routines that are assembly on the DS (decimal
// arithmetic, locks, bit counting), or that build.py cannot take from the
// decompiled source (array destructors with an exception range, std::string's
// two workhorses). The rest of these is in hle.c.
#include <math.h>
#include <stdarg.h>
#include <string.h>
#include "ds.h"

#define HLE_FN(name) hle_##name
void hle_OS_SpinWait(u32 cycles);
void hle_MI_CpuCopy8(const void *src, void *dst, u32 size);

// ---- CodeWarrior runtime: float and double ----
// Values travel as words, as in the ARM registers. Natively compiled code uses
// the host's instructions instead of calling these. (On the DS the comparisons
// also leave their answer in the flags, which only compiled ARM code reads.)
static double d_of(u64 v) { double d; memcpy(&d, &v, 8); return d; }
static float f_of(u32 v) { float f; memcpy(&f, &v, 4); return f; }
// (The routines' own NaN has all bits but the sign set.)
static u64 d_bits(double d) { u64 v; memcpy(&v, &d, 8); return d != d ? ~(u64)0 >> 1 : v; }
static u32 f_bits(float f) { u32 v; memcpy(&v, &f, 4); return f != f ? ~0u >> 1 : v; }

u64 HLE_FN(_dadd)(u64 a, u64 b) { return d_bits(d_of(a) + d_of(b)); }
u64 HLE_FN(RuntimeDoubleSubtract)(u64 a, u64 b) { return d_bits(d_of(a) - d_of(b)); }
u64 HLE_FN(RuntimeDoubleMultiply)(u64 a, u64 b) { return d_bits(d_of(a) * d_of(b)); }
u64 HLE_FN(RuntimeDoubleDivide)(u64 a, u64 b) { return d_bits(d_of(a) / d_of(b)); }
u64 HLE_FN(RuntimeDoubleSqrt)(u64 a) { return d_bits(sqrt(d_of(a))); }
u32 HLE_FN(_fadd)(u32 a, u32 b) { return f_bits(f_of(a) + f_of(b)); }
u32 HLE_FN(_fsub)(u32 a, u32 b) { return f_bits(f_of(a) - f_of(b)); }
u32 HLE_FN(RuntimeFloatMul)(u32 a, u32 b) { return f_bits(f_of(a) * f_of(b)); }
u32 HLE_FN(RuntimeFloatDivide)(u32 a, u32 b) { return f_bits(f_of(a) / f_of(b)); }
u32 HLE_FN(RuntimeDoubleToFloat)(u64 a) { return f_bits((float)d_of(a)); }
u64 HLE_FN(RuntimeFloatToDouble)(u32 a) { return d_bits(f_of(a)); }
u64 HLE_FN(IntToDouble)(s32 a) { return d_bits(a); }
u64 HLE_FN(U32ToDouble)(u32 a) { return d_bits(a); }
u32 HLE_FN(IntToFloat)(s32 a) { return f_bits((float)a); }

// Out of range the routines give the nearest end; NaN counts as infinite.
static u32 to_int(u64 magnitude, int negative, int huge) {
    if (huge || magnitude >= 0x80000000u) return negative ? 0x80000000u : 0x7fffffffu;
    return negative ? -(u32)magnitude : (u32)magnitude;
}
u32 HLE_FN(DoubleToInt)(u64 a) {
    double m = fabs(d_of(a));
    int huge = !(m < 2147483648.0);
    return to_int(huge ? 0 : (u64)(s64)m, (int)(a >> 63), huge);
}
u32 HLE_FN(FloatToInt)(u32 a) {
    float m = fabsf(f_of(a));
    int huge = !(m < 2147483648.0f);
    return to_int(huge ? 0 : (u64)(s64)m, (int)(a >> 31), huge);
}
u64 HLE_FN(RuntimeDoubleToULongLong)(u64 a) {
    double d = d_of(a);
    if (d != d || d >= 18446744073709551616.0) return ~(u64)0;
    return d <= 0 ? 0 : (u64)d;
}

u32 HLE_FN(RuntimeDoubleGreater)(u64 a, u64 b) { return d_of(a) > d_of(b); }
u32 HLE_FN(RuntimeDoubleGreaterEqual)(u64 a, u64 b) { return d_of(a) >= d_of(b); }
u32 HLE_FN(RuntimeDoubleLessThan)(u64 a, u64 b) { return d_of(a) < d_of(b); }
u32 HLE_FN(RuntimeDoubleLessEqual)(u64 a, u64 b) { return d_of(a) <= d_of(b); }
u32 HLE_FN(RuntimeDoubleEqual)(u64 a, u64 b) { return d_of(a) == d_of(b); }
u32 HLE_FN(RuntimeDoubleCompare)(u64 a, u64 b) { return d_of(a) != d_of(b); }
u32 HLE_FN(FloatCompareLess)(u32 a, u32 b) { return f_of(a) < f_of(b); }

// ---- C++ runtime: destructors of arrays, last element first ----
typedef void (*Destructor)(u32 object);
void HLE_FN(__cxa_vec_cleanup)(u32 array, u32 count, u32 size, u32 destroy) {
    if (!destroy) return;
    Destructor f = (Destructor)port_native(destroy);
    for (u32 at = array + count * size; count; --count) f(at -= size);
}
void HLE_FN(DestroyConstructedRange)(u32 begin, u32 end, u32 size, u32 destroy) {
    while (end > begin) ((Destructor)port_native(destroy))(end -= size);
}

// ---- std::string (include/wwdiy/msl/basic_string.h describes its three words) ----
enum { OPERATOR_NEW = 0x02002840, OPERATOR_DELETE = 0x02002878 };
enum { SHORT_CAPACITY = 11, STRING_MAX = 0x7ffffffe };
#define STRING_STEP(n) (((n) + 15) & ~15u)

static u8 *string_new(u32 size) { return ((u8 *(*)(u32))port_native(OPERATOR_NEW))(size); }
static void string_delete(void *p) { ((void (*)(void *))port_native(OPERATOR_DELETE))(p); }
static u32 string_size(const u32 *s) { return s[0] & 1 ? s[1] : (s[0] & 0xff) >> 1; }
static u8 *string_text(u32 *s) { return s[0] & 1 ? (u8 *)DSPTR(s[2]) : (u8 *)s + 1; }
static void string_set_long(u32 *s, u8 *text, u32 size, u32 capacity) {
    s[0] = capacity << 1 | 1;
    s[1] = size;
    s[2] = (u32)(uintptr_t)text;
}
static void string_set_short(u32 *s, u32 size) { *(u8 *)s = (u8)(size << 1 | (*(u8 *)s & 1)); }

void HLE_FN(StringReserve)(u32 *s, u32 capacity) {
    if (capacity > STRING_MAX) port_fatal("std::string: %u characters", capacity);
    int is_long = s[0] & 1;
    u32 size = string_size(s), old = is_long ? s[0] >> 1 : SHORT_CAPACITY;
    if (capacity < size) capacity = size;
    capacity = capacity + 1 <= SHORT_CAPACITY ? SHORT_CAPACITY : STRING_STEP(capacity + 1);
    if (capacity == old) return;
    u8 *from = string_text(s);
    u8 *to = capacity == SHORT_CAPACITY ? (u8 *)s + 1 : string_new(capacity);
    memmove(to, from, size);
    to[size] = 0;
    if (is_long) string_delete(from);
    if (capacity == SHORT_CAPACITY) {
        s[0] &= ~1u;
        string_set_short(s, size);
    } else {
        string_set_long(s, to, size, capacity);
    }
}

// Puts [first, last) in the place of `count` characters at `position`.
u32 *HLE_FN(StringReplaceRange)(u32 *s, u32 position, u32 count, const u8 *first, const u8 *last) {
    int is_long = s[0] & 1;
    u32 size = string_size(s), capacity = is_long ? s[0] >> 1 : SHORT_CAPACITY;
    u8 *text = string_text(s);
    if (position > size) port_fatal("std::string: position %u of %u", position, size);
    u32 removed = count < size - position ? count : size - position, added = (u32)(last - first);
    if (added > STRING_MAX || size - removed > STRING_MAX - added) port_fatal("std::string: too long");
    u32 result = size - removed + added, tail = size - position - removed;
    if (result >= capacity) {
        capacity = STRING_STEP(capacity);
        while (capacity < result + 1) capacity = STRING_STEP(capacity * 2);
        u8 *to = string_new(capacity);
        memcpy(to, text, position);
        memmove(to + position, first, added);
        memcpy(to + position + added, text + position + removed, tail);
        to[result] = 0;
        if (is_long) string_delete(text);
        string_set_long(s, to, result, capacity);
        return s;
    }
    // New characters from this string's own tail: keep them from the move.
    u8 *copy = 0;
    if (tail && text + position + added < last && last <= text + size) {
        copy = string_new(added + 1);
        memcpy(copy, first, added);
        first = copy;
    }
    memmove(text + position + added, text + position + removed, tail);
    memmove(text + position, first, added);
    text[result] = 0;
    if (is_long) s[1] = result;
    else string_set_short(s, result);
    if (copy) string_delete(copy);
    return s;
}

int HLE_FN(snprintf)(char *dst, u32 size, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    int n = ((int (*)(char *, u32, const char *, va_list))port_native(0x020aaff4))(dst, size, format, arguments);
    va_end(arguments);
    return n;
}

// ---- SDK: locks ----
// Free lock numbers: one bit each, 64-95 in the first word, 96-127 in the next.
enum { FREE_LOCKS = 0x027fffb0 };
s32 HLE_FN(OS_GetLockID)(void) {
    for (int i = 0; i < 2; ++i) {
        u32 word = DS32(FREE_LOCKS + 4 * i);
        if (!word) continue;
        int n = __builtin_clz(word);
        DS32(FREE_LOCKS + 4 * i) = word & ~(0x80000000u >> n);
        return 0x40 + 32 * i + n;
    }
    return -3;
}
void HLE_FN(OS_ReleaseLockID)(u32 id) {
    int second = id >= 0x60;
    DS32(FREE_LOCKS + 4 * second) |= 0x80000000u >> (id - (second ? 0x60 : 0x40));
}
u32 HLE_FN(MI_SwapWord)(u32 value, volatile u32 *at) { u32 old = *at; *at = value; return old; }
s32 HLE_FN(OS_UnLockCartridge)(u32 id) { return ((s32 (*)(u32))port_native(0x02092b04))(id); }

// ---- SDK: the memory protection unit, which the port does not have ----
void HLE_FN(OS_EnableProtectionUnit)(void) {}
void HLE_FN(OS_DisableProtectionUnit)(void) {}
void HLE_FN(OS_SetDPermissionsForProtectionRegion)(u32 clear, u32 set) { (void)clear; (void)set; }
void HLE_FN(OS_SetProtectionRegion1)(u32 region) { (void)region; }
void HLE_FN(OS_SetProtectionRegion2)(u32 region) { (void)region; }

// ---- SDK: waiting for the ARM7, whose answer opens the library's lock ----
enum { MIC_LOCK = 0x021d66b0, RTC_LOCK = 0x021d6704 };
void HLE_FN(MicWaitBusy)(void) { while (DS32(MIC_LOCK) == 1) hle_OS_SpinWait(64); }
void HLE_FN(RtcWaitBusy)(void) { while (DS32(RTC_LOCK) == 1) hle_OS_SpinWait(64); }

// ---- SDK: others ----
void HLE_FN(OSi_AlarmHandler)(void) { ((void (*)(void))port_native(0x02094a20))(); }
void HLE_FN(GXi_NopClearFifo128_)(volatile u32 *fifo) { for (int i = 0; i < 128; ++i) fifo[i & 3] = 0; }
void HLE_FN(NNS_SndPlayerSetTempoRatio)(const u32 *handle, u32 ratio) {
    if (*handle) ((void (*)(u32, u32))port_native(0x02095f2c))(DS8(*handle + 0x3c), ratio);
}
static u32 leading_zeros(u32 v) { return v ? (u32)__builtin_clz(v) : 32; }
u32 HLE_FN(OsCountZeroBits)(u32 v) { return leading_zeros(v); }
u32 HLE_FN(WcmCountLeadingZero)(u32 v) { return leading_zeros(v); }
u32 HLE_FN(WcmCountBits)(u32 v) { return (u32)__builtin_popcount(v); }
void HLE_FN(md5_char_from_long)(void *dst, const void *src, u32 size) { hle_MI_CpuCopy8(src, dst, size); }
u32 HLE_FN(get48bits_3)(const u16 *p) { return p[-2] | (u32)p[-1] << 16; }
u64 HLE_FN(get64bits)(const u16 *p) { return p[-3] | (u32)p[-2] << 16 | (u64)(p[-1] | (u32)p[0] << 16) << 32; }

// SHA-1 over `size` bytes, in whole blocks of 64.
void HLE_FN(HashBlockTransform)(u32 *state, const u8 *data, s32 size) {
    do {
        u32 w[80], a = state[0], b = state[1], c = state[2], d = state[3], e = state[4];
        for (int i = 0; i < 16; ++i, data += 4) w[i] = (u32)data[0] << 24 | data[1] << 16 | data[2] << 8 | data[3];
        for (int i = 16; i < 80; ++i) {
            u32 x = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
            w[i] = x << 1 | x >> 31;
        }
        for (int i = 0; i < 80; ++i) {
            u32 f = i < 20 ? ((c ^ d) & b) ^ d : i < 40 ? b ^ c ^ d : i < 60 ? ((b | c) & d) | (b & c) : b ^ c ^ d;
            u32 k = i < 20 ? 0x5a827999 : i < 40 ? 0x6ed9eba1 : i < 60 ? 0x8f1bbcdc : 0xca62c1d6;
            u32 t = (a << 5 | a >> 27) + f + e + k + w[i];
            e = d; d = c; c = b << 30 | b >> 2; b = a; a = t;
        }
        state[0] += a; state[1] += b; state[2] += c; state[3] += d; state[4] += e;
        size -= 64;
    } while (size > 0);
}

// ---- the C library's console: a debugger on the DS ----
void HLE_FN(SemihostWrite)(const char *c) { if (port_verbose) port_log("console: %c", *c); }
int HLE_FN(SemihostReadChar)(void) { return -1; }
void HLE_FN(DebugBreakSemihost)(void) { port_fatal("the game ended itself"); }
