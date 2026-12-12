/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateTrackSliderTowardValue ov018_021e92bc_usa_switch_mode
#define SetAnimationIfChanged target_0200aa6c
#define _s32_div_f target_020b3f68
#define ResetTrackPan target_021ebd6c_a3
#define DynamicCast target_020b6384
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


extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2bac;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
s32 _s32_div_f(s32, s32);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void  ResetTrackPan(s32, s32, s32);
void SetAnimationIfChanged(void *, s32);

void AnimateTrackSliderTowardValue(s32 arg0, void *arg1) {
    u32 temp_r1;
    s16 temp_r1_2;
    u32 temp_r1_3;
    u32 temp_r1_4;
    void *temp_r0;
    void *temp_r0_2;
    void *var_r0;
    s16 temp_r2;

    var_r0 = arg1;
    if (arg1 != NULL) {
        var_r0 = (void *) DynamicCast((s32 *) var_r0, &target_020c0544, &target_020c0588, -1);
    }
    temp_r2 = M2C_FIELD(arg1, s16 *, 0x14);
    temp_r1 = M2C_FIELD((((M2C_FIELD(((u8 *)((target_021a2c50 + (target_021a2bac * 0x114))) + (s32)(target_021a2c48)), u8 *, 0x10C) + 2) * 0x170) + arg0), s16 *, 0x210A0);
    if (temp_r1 == temp_r2) {
        if (M2C_FIELD(arg0, s32 *, 0x2B740) == 1) {
            temp_r1_2 = M2C_FIELD(var_r0, s16 *, 0x140);
            temp_r1_3 = temp_r1_2 - 0x7A;
            switch (temp_r1_3) {
            case 0:
            case 4:
            case 6:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x7C);
                return;
            case 1:
            case 5:
            case 7:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x7D);
                return;
            }
        } else {
            temp_r1_2 = M2C_FIELD(var_r0, s16 *, 0x140);
            temp_r1_4 = temp_r1_2 - 0x7C;
            switch (temp_r1_4) {
            default:
                break;
            case 0:
            case 2:
            case 4:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x7A);
                return;
            case 1:
            case 3:
            case 5:
                SetAnimationIfChanged(var_r0 + 0xC8, 0x7B);
                return;
            }
        }
    } else {
        if ((s32) temp_r2 < (s32) temp_r1) {
            M2C_FIELD(arg1, s16 *, 0x14) = (s16) (temp_r2 + 2);
            temp_r0 = var_r0 + 0xC8;
            if (M2C_FIELD(arg0, s32 *, 0x2B740) == 1) {
                SetAnimationIfChanged(temp_r0, 0x81);
            } else {
                SetAnimationIfChanged(temp_r0, 0x7F);
            }
            ResetTrackPan(arg0, target_021a2c48, _s32_div_f((M2C_FIELD(arg1, s16 *, 0x14) - 0x80) << 6, 0x30));
            return;
        }
        if ((s32) temp_r2 <= (s32) temp_r1) {
            return;
        }
        M2C_FIELD(arg1, s16 *, 0x14) = (s16) (temp_r2 - 2);
        temp_r0_2 = var_r0 + 0xC8;
        if (M2C_FIELD(arg0, s32 *, 0x2B740) == 1) {
            SetAnimationIfChanged(temp_r0_2, 0x80);
        } else {
            SetAnimationIfChanged(temp_r0_2, 0x7E);
        }
        ResetTrackPan(arg0, target_021a2c48, _s32_div_f((M2C_FIELD(arg1, s16 *, 0x14) - 0x80) << 6, 0x30));
    }
}
