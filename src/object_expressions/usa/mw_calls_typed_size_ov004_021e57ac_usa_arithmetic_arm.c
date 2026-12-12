/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuEntryButtons ov004_021e57ac_usa_arithmetic
#define ActivateButtonAndPlaySound target_02037bd4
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


M2C_UNK ActivateButtonAndPlaySound();

void UpdateMenuEntryButtons(void *arg0) {
    s32 temp_r7;
    s32 var_r8;
    u32 temp_r0;

    var_r8 = 0;
    do {
        temp_r0 = M2C_FIELD((arg0 + (var_r8 * 4)), u32 *, 0x2BB4);
        switch (temp_r0) {
        default:
            break;
        case 0:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, 9, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0x20, 0);
            break;
        case 1:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, ((s32) (var_r8 + ((u32) (var_r8 >> 2) >> 0x1D)) >> 3) + 4, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0, 0);
            break;
        case 2:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, (s32) (var_r8 + ((u32) (var_r8 >> 2) >> 0x1D)) >> 3, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0, 0);
            break;
        case 3:
            ActivateButtonAndPlaySound(arg0, (var_r8 * 0x170) + (arg0 + 0x1B430), 0, 8, 0);
            ActivateButtonAndPlaySound(arg0, ((var_r8 + 0x21) * 0x170) + (arg0 + 0x1B430), 0, 0, 0);
            break;
        }
        var_r8 += 1;
    } while (var_r8 < 0x20);
}

