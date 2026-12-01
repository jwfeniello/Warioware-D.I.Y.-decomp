/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_021a3460;
s8 * target_0200c46c(M2C_UNK *, s32);
void target_02038700(void *, void *, u8, s32, s32);
void target_020393ac(void *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
void target_021f2a08(void *);

void ov018_021f2964_eur_m2c_stackargs_sweep_sp2p4_byte(void *arg0, s32 arg1) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    s32 outgoing_0;
    s8 *temp_r0;

    outgoing_0 = 0;
    target_02038700(arg0, (void *) arg1, 0U, 1, outgoing_0);
    temp_r0 = target_0200c46c(&target_021a3460, 0x160009);
    outgoing_0 = 0x15;
    outgoing_4 = 9;
    outgoing_8 = 2;
    outgoing_c = 0xC;
    outgoing_10 = 2;
    outgoing_14 = ((void *)arg0) + 0x2500;
    outgoing_18 = temp_r0;
    outgoing_1c = 0x220;
    outgoing_20 = 0;
    outgoing_24 = 1;
    outgoing_28 = 2;
    outgoing_2c = 0xB;
    outgoing_30 = 0xC;
    target_020393ac(arg0, 1, 0, 0x1EU, (u16) outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
    target_021f2a08(arg0);
}

