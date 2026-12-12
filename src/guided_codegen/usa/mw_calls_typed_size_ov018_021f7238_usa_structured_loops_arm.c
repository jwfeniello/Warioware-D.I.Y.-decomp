/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveSongRecord ov018_021f7238_usa_structured_loops
#define CopySoundPattern target_021f719c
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 CopySoundPattern();
extern u8 *target_021a2c1c;

void MoveSongRecord(void *arg0, s32 arg1, s32 arg2) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[272];
    } frame;

    s32 var_r4;
    s32 var_r4_2;
    u8 *temp_r2;
    u8 *temp_r2_2;

    CopySoundPattern(arg0, (M2C_UNK *) ((arg1 * 0x114) + (s32) (target_021a2c1c + 7)), &frame.sp0);
    if (arg1 < arg2) {
        var_r4 = arg1 + 1;
        while (var_r4 < arg2) {
            temp_r2 = target_021a2c1c + 7;
            CopySoundPattern(arg0, (M2C_UNK *) ((var_r4 * 0x114) + (s32) temp_r2), (M2C_UNK *) (((var_r4 - 1) * 0x114) + (s32) temp_r2));
            var_r4 += 1;
        }
        CopySoundPattern(arg0, &frame.sp0, (M2C_UNK *) (((arg2 - 1) * 0x114) + (s32) (target_021a2c1c + 7)));
        return;
    }
    var_r4_2 = arg1 - 1;
    while (var_r4_2 >= arg2) {
        temp_r2_2 = target_021a2c1c + 7;
        CopySoundPattern(arg0, (M2C_UNK *) ((var_r4_2 * 0x114) + (s32) temp_r2_2), (M2C_UNK *) (((var_r4_2 + 1) * 0x114) + (s32) temp_r2_2));
        var_r4_2 -= 1;
    }
    CopySoundPattern(arg0, &frame.sp0, (M2C_UNK *) ((arg2 * 0x114) + (s32) (target_021a2c1c + 7)));
}
