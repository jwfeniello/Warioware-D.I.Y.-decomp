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


 target_0221bebc();

u32 ov030_02220ff4_usa_context(u32 arg0, s32 arg1, s32 arg2) {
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
        var_r0 = 6;
        var_r2 = -0x32;
        break;
    case 2:
        var_r0 = 6;
        var_r2 = -0x1E;
        break;
    case 3:
        var_r0 = 6;
        var_r2 = -0x14;
        break;
    case 4:
        var_r0 = 6;
        var_r2 = -0x28;
        break;
    case 5:
        var_r0 = 9;
        var_r2 = -1;
        break;
    case 6:
        var_r0 = 9;
        var_r2 = -2;
        break;
    }
    target_0221bebc((s32) var_r0, var_r2 + 0xFFFEB3F8);
    return temp_r4;
}

u32 ov030_02220f80_usa_context(u32 arg0, s32 arg1, s32 arg2) {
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
    target_0221bebc((s32) var_r0, var_r2 + 0xFFFEC398);
    return temp_r4;
}

