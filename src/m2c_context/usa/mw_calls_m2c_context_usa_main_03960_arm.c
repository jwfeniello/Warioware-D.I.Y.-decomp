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


 target_02094b80();
 target_020962ac();
extern M2C_UNK *target_021d4a20;
extern s32 target_02094b6c();

s32 main_0209681c_usa_context(void) {
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = target_02094b6c();
    if (M2C_FIELD(&target_021d4a20, s32 *, 8) == 0) {
        var_r4 = M2C_FIELD(&target_021d4a20, s32 *, 4);
    } else {
        var_r4 = M2C_FIELD(&target_021d4a20, s32 *, 0x20);
    }
    target_02094b80(temp_r0);
    return var_r4;
}

void main_02096100_usa_context(s32 arg0, s32 arg1) {
    target_020962ac(0x1B, arg0, arg1, 0U, 0);
}

void main_02096194_usa_context(s32 arg0, s32 arg1) {
    target_020962ac(0x1E, arg0, arg1, 0U, 0);
}

void main_020961b4_usa_context(s32 arg0, s32 arg1) {
    target_020962ac(0x1F, arg0, arg1, 0U, 0);
}

void main_020960e0_usa_context(s32 arg0, s32 arg1) {
    target_020962ac(0x1A, arg0, arg1, 0U, 0);
}

void main_020961d4_usa_context(s32 arg0, s32 arg1) {
    target_020962ac(0x20, arg0, arg1, 0U, 0);
}

s32 main_02096848_usa_context(u32 arg0) {
    s32 temp_r0;
    s32 var_r4;

    temp_r0 = target_02094b6c();
    if (arg0 > (u32) M2C_FIELD(&target_021d4a20, u32 *, 4)) {
        if ((u32) (arg0 - M2C_FIELD(&target_021d4a20, u32 *, 4)) < 0x80000000U) {
            var_r4 = 0;
        } else {
            var_r4 = 1;
        }
    } else if ((u32) (M2C_FIELD(&target_021d4a20, u32 *, 4) - arg0) < 0x80000000U) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    target_02094b80(temp_r0);
    return var_r4;
}

