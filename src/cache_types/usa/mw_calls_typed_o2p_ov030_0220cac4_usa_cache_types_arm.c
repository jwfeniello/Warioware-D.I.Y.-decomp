/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DC_InvalidateRange target_02093df0
#define MemFill32_0209561c target_0209561c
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
extern M2C_UNK target_02252720;
extern s32 target_02087204();
extern s32 DC_InvalidateRange();
extern s32 MemFill32_0209561c();
extern s32 target_0220cb6c();
extern s32 target_0220ed38();

void ov030_0220cac4_usa_cache_types(s32 arg0) {
    s32 temp_r0;
    s32 var_r1;
    s8 temp_r0_2;
    unsigned int var_r2;
    void *var_r2_2;

    var_r2 = M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), u8 *, 0x22);
    if (var_r2 == 0) {
        var_r2 = target_0220cb6c((u32) arg0);
    }
    M2C_FIELD(M2C_FIELD(&target_02252720, void **, 0xC), u8 *, 0x17) = var_r2;
    temp_r0 = target_02087204(0);
    if (temp_r0 != 0) {
        DC_InvalidateRange(temp_r0, 0x20);
        target_0220ed38(temp_r0, M2C_FIELD(&target_02252720, void **, 0xC) + 0x18);
    }
    var_r1 = 0;
    var_r2_2 = M2C_FIELD(&target_02252720, void **, 0xC);
loop_5:
    temp_r0_2 = M2C_FIELD(var_r2_2, s8 *, 0x18);
    if (((s32) temp_r0_2 < 0x20) || ((s32) temp_r0_2 > 0x7E)) {
        MemFill32_0209561c((u32) (M2C_FIELD(&target_02252720, void **, 0xC) + 0x18), 0, 0xAU);
        return;
    }
    var_r1 += 1;
    var_r2_2 += 1;
    if (var_r1 >= 0xA) {
        return;
    }
    goto loop_5;
}
