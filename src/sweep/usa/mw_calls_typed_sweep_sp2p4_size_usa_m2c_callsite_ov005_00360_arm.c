/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferTimeExpired ov005_021f0800_usa_m2c_callsite_sweep_sp2p4_natural_s
#define GetActiveTransferEntry target_021f0910_a2
#define GetTransferTimeRemaining target_021efc98
/* NAMES END */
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
extern void *target_021a2b90;
void *  GetActiveTransferEntry(s32, s32);
void GetTransferTimeRemaining(u32, s32 *, s32 *, s32 *, s32 *);

s32 IsTransferTimeExpired(u32 arg0) {
    s32 *outgoing_0;
    s32 spC;
    s32 sp8;
    s32 sp4;

    if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
        return 0;
    }
    spC = 0;
    sp8 = 0;
    sp4 = 0;
    outgoing_0 = GetActiveTransferEntry((s32) arg0, 0);
    GetTransferTimeRemaining(arg0, &spC, &sp8, &sp4, outgoing_0);
    if ((spC <= 0) && (sp8 <= 0) && (sp4 <= 0)) {
        return 1;
    }
    return 0;
}

