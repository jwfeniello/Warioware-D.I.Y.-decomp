/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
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


void * target_0220c9b8(s32);
void MemFill32_0209561c(u32, s32, u32);
void MemCopyAsm(void *, u32, u32);

void ov030_0220c70c_usa_narrow_args(u8 *arg0, void *arg1, u8 arg2) {
    s32 var_r2;
    u32 var_r2_2;
    u8 temp_r1;
    void *temp_r0;
    void *temp_r0_2;

    temp_r0 = target_0220c9b8(0x10);
    M2C_FIELD(temp_r0, u8 *, 0xD0C) = (u8) ((M2C_FIELD(temp_r0, u8 *, 0xD0C) & ~0xF) | 1);
    MemFill32_0209561c((u32) temp_r0, 0, 0xF0U);
    var_r2 = 0;
loop_1:
    temp_r1 = arg0[var_r2];
    if (temp_r1 != 0) {
        temp_r0_2 = temp_r0 + var_r2;
        var_r2 += 1;
        M2C_FIELD(temp_r0_2, u8 *, 0x40) = temp_r1;
        if (var_r2 < 0x20) {
            goto loop_1;
        }
    }
    if ((arg1 != NULL) && (arg2 != 0)) {
        if (arg2 == 1) {
            var_r2_2 = 5;
        } else if (arg2 == 2) {
            var_r2_2 = 0xD;
        } else {
            var_r2_2 = 0x10;
        }
        MemCopyAsm(arg1, (u32) (temp_r0 + 0x80), var_r2_2);
        M2C_FIELD(temp_r0, u8 *, 0xE6) = (u8) ((M2C_FIELD(temp_r0, u8 *, 0xE6) & ~3) | (arg2 & 3));
        return;
    }
    M2C_FIELD(temp_r0, u8 *, 0xE6) = (u8) (M2C_FIELD(temp_r0, u8 *, 0xE6) & ~3);
}

