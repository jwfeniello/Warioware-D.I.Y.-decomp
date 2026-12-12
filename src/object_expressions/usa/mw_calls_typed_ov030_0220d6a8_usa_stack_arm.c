/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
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


M2C_UNK MemCopyAsm();
M2C_UNK target_0220ed10();
M2C_UNK target_0220eda8();

s32 ov030_0220d6a8_usa_stack(void *arg0, u32 arg1, u8 *arg2) {
    void *var_r0;

    var_r0 = arg0;
    switch (arg1) {
    case 2:
        var_r0 += 0x100;
        
    case 1:
        var_r0 += 0x100;
        
    case 0:
        *arg2 = (u8) ((u32) (M2C_FIELD(var_r0, u8 *, 0xE6) << 0x1E) >> 0x1E);
        MemCopyAsm(var_r0 + 0x80, arg2 + 2, 0x10);
        break;
    case 5:
        var_r0 += 0x100;
        
    case 4:
        var_r0 += 0x100;
        
    case 3:
        *arg2 = 1;
        MemCopyAsm(var_r0 + 0xD1, arg2 + 2, 5);
        break;
    case 6:
        *arg2 = 2;
        target_0220eda8((M2C_FIELD(var_r0, u8 *, 0xD13) * 0xC0) + (s32) (var_r0 + 0x47C), arg2 + 2);
        break;
    case 7:
        *arg2 = 2;
        target_0220ed10((M2C_FIELD(var_r0, u8 *, 0xD13) * 0xC0) + (s32) (var_r0 + 0x47C), arg2 + 2);
        break;
    case 8:
    case 9:
        break;
    }
    if (*arg2 != 0) {
        return 1;
    }
    return 0;
}

