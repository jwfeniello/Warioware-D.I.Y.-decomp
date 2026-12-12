/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillBackgroundLayerDma main_02008e38_usa_operand_width
#define FlushAndStartDmaFill target_02002b4c_a3951875510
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


extern s32 target_020c88a4;
void  target_02002b4c_a5(M2C_UNK *, s32, u16, u8, s32);

void FillBackgroundLayerDma(void *arg0, s32 arg1, s32 arg2, u16 arg3) {
    extern void FlushAndStartDmaFill(M2C_UNK *, s32, u16, s32, s32);
    extern void target_02002b4c_a1982784188(M2C_UNK *, s32, u16, s32, s32);
    s32 outgoing_0;
    s32 temp_lr;
    s32 var_r0;

    temp_lr = M2C_FIELD(arg0, s32 *, 4);
    if (temp_lr == 0) {
        return;
    }
    if (arg3 & 1) {
        return;
    }
    if (M2C_FIELD(arg0, u16 *, 0xE) == 1) {
        var_r0 = 1;
    } else {
        var_r0 = 2;
    }
    switch (var_r0) {
    case 1:
        outgoing_0 = 1;
        target_02002b4c_a1982784188(&target_020c88a4, temp_lr + arg1, (u16) ((u8) arg2 | ((u8) arg2 << 8)), arg3, outgoing_0);
        return;
    case 2:
        outgoing_0 = 1;
        FlushAndStartDmaFill(&target_020c88a4, temp_lr + arg1, arg2, arg3, outgoing_0);
        return;
    }
}
