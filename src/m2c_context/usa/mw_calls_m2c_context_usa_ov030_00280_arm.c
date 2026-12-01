/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


 target_0221854c();
extern M2C_UNK target_02252a08;

u32 ov030_02218620_usa_context(u32 arg0, s32 arg1, s32 arg2) {
    s32 var_r2;
    u32 temp_r4;
    u32 var_r0;

    var_r0 = arg0;
    var_r2 = arg2;
    temp_r4 = var_r0;
    if (temp_r4 == 0) {
        return 0U;
    }
    switch (temp_r4) {
    default:
        break;
    case 1:
        var_r0 = 9;
        var_r2 = -1;
        break;
    case 2:
        var_r0 = 9;
        var_r2 = -2;
        break;
    case 3:
        var_r0 = 6;
        var_r2 = -0xA;
        break;
    case 4:
        var_r0 = 6;
        var_r2 = -0x14;
        break;
    }
    target_0221854c(var_r0, var_r2 + 0xFFFF11B8);
    return temp_r4;
}

void ov030_02219488_usa_context(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x2C) = arg2;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x30) = arg3;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x34) = arg4;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x38) = arg5;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x3C) = arg6;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x40) = arg7;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s8 *, 0x1D) = 0;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s8 *, 0x1E) = 0;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1F) = 0U;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s8 *, 0x1C) = 0;
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0) = 1;
    if (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) == 0) {
        M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1F) = (u8) (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1F) + 1);
    }
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1F) = (u8) (M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1F) + 1);
}

