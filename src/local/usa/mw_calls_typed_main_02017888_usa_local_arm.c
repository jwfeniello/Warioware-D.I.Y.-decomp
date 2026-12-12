/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlushAndStartDmaTransfer main_02017888_usa_local
#define DC_FlushRange target_02093e28
#define MemFill32 target_02095568
#define WaitCardCommand target_0209b210
#define ReturnZero_02093934 target_02093934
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


M2C_UNK DC_FlushRange();
M2C_UNK MemFill32();
M2C_UNK WaitCardCommand();
s32 ReturnZero_02093934();

u32 FlushAndStartDmaTransfer(void *arg0) {
    u32 temp_r0_2;
    u32 temp_r0;

    MemFill32(0, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
    DC_FlushRange(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
    temp_r0_2 = (u32) (M2C_FIELD(arg0, u8 *, 0x2C) << 0x1F) >> 0x1F;
    if (temp_r0_2 != 0) {
        return temp_r0_2;
    }
    if (ReturnZero_02093934() == 0) {
        WaitCardCommand(arg0 + 0x10);
    }
    temp_r0 = (M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | 1;
    M2C_FIELD(arg0, u8 *, 0x2C) = temp_r0;
    return (u32) temp_r0;
}

