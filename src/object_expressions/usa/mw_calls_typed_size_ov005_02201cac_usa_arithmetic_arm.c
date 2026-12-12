/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSelectionControlVisibility ov005_02201cac_usa_arithmetic
#define SetControlVisibility target_0200ea20
#define IsTransferReceiveModeActive target_021ea9f4
#define SeekControlAnimationToEnd target_0200e360
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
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


M2C_UNK SeekControlAnimationToEnd();
M2C_UNK SetControlVisibility();
M2C_UNK SetAnimationActive();
M2C_UNK SetEntryAnimation();
s32 IsTransferReceiveModeActive();

void SetTransferSelectionControlVisibility(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r1;
    s32 var_r7;

    var_r7 = 1;
    do {
        temp_r5 = var_r7 * 0x170;
        SetAnimationActive((arg0 + 0x45B4) + temp_r5, arg1);
        if (arg2 != 0) {
            SeekControlAnimationToEnd((arg0 + 0x45B4) + temp_r5);
        }
        if (arg1 == 0) {
            SetEntryAnimation((arg0 + 0x45B4) + temp_r5, 0, 0);
        }
        var_r7 += 1;
    } while (var_r7 < 3);
    if (IsTransferReceiveModeActive(arg0) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetControlVisibility((s32) (arg0 + 0x4724), var_r1);
    SetControlVisibility((s32) (arg0 + 0x4894), IsTransferReceiveModeActive(arg0));
}

