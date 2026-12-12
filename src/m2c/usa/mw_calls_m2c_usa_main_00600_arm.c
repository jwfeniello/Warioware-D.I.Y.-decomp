/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeAbsDistanceStep main_02013630_usa_m2c
#define Abs_020a7c54 target_020a7c54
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


s32 Abs_020a7c54();

void ComputeAbsDistanceStep(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r1;

    M2C_FIELD(arg0, s32 *, 0x2C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x30) = arg2;
    M2C_FIELD(arg0, s32 *, 0x34) = arg3;
    M2C_FIELD(arg0, s32 *, 0x38) = arg4;
    if (arg5 != 0) {
        temp_r1 = M2C_FIELD(arg0, s32 *, 0x34);
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x2C);
        if (temp_r0 > temp_r1) {
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r1 + 1);
        } else if (temp_r0 < temp_r1) {
            M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (temp_r0 + 1);
        }
        temp_r1_2 = M2C_FIELD(arg0, s32 *, 0x38);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x30);
        if (temp_r0_2 > temp_r1_2) {
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_r1_2 + 1);
        } else if (temp_r0_2 < temp_r1_2) {
            M2C_FIELD(arg0, s32 *, 0x30) = (s32) (temp_r0_2 + 1);
        }
    }
    M2C_FIELD(arg0, s32 *, 0x40) = Abs_020a7c54(arg3 - arg1);
    M2C_FIELD(arg0, s32 *, 0x44) = Abs_020a7c54(arg4 - arg2);
    if (arg1 < arg3) {
        var_r1 = 1;
    } else {
        var_r1 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x48) = var_r1;
    if (arg2 < arg4) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x4C) = var_r0;
    temp_r1_3 = M2C_FIELD(arg0, s32 *, 0x44);
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x40);
    if (temp_r0_3 > temp_r1_3) {
        var_r0_2 = temp_r0_3 + ((u32) temp_r0_3 >> 0x1F);
    } else {
        var_r0_2 = temp_r1_3 + ((u32) temp_r1_3 >> 0x1F);
    }
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32) (var_r0_2 >> 1);
}

