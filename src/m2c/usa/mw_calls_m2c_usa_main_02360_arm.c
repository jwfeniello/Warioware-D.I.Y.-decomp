/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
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


 gsifree();
 target_02057560();
 target_02057564();
 target_02057568();
 target_02057d64();
 target_02057ef0();
 target_02059e60();
 target_0205a59c();
 target_0205a718();
extern s32 target_0205808c();
extern s32 target_021ccd68;
extern s32 target_021ccd7c;
s32 target_02057418();

void main_0205a508_usa_m2c(void) {
    target_0205a718();
}

void main_0205a01c_usa_m2c(void) {
    s32 temp_r1;

    target_02057564();
    temp_r1 = target_021ccd7c - 1;
    target_021ccd7c = temp_r1;
    if (temp_r1 == 0) {
        target_02057ef0();
        if (target_021ccd68 != 0) {
            gsifree();
            target_021ccd68 = 0;
        }
        target_02057568();
        target_02057560();
        return;
    }
    target_02057568();
}

s32 main_020580f4_usa_m2c(M2C_UNK *arg0, u32 *arg1) {
    u32 sp4;
    s8 sp0;
    s32 var_r0;

    sp0 = 0;
    if (target_02057418(arg0, &sp0, 1) == 0) {
        return 0;
    }
    if (sp0 != 0x30) {
        return 0;
    }
    if (target_02057418(arg0, &sp0, 1) == 0) {
        return 0;
    }
    if ((sp0 & 0x80) == 0x80) {
        sp0 ^= 0x80;
        sp4 = 0;
        if (target_0205808c(arg0, &sp4, (u32) sp0) == 0) {
            return 0;
        }
        if ((s32) sp4 > (s32) (M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(arg0, s32 *, 0x10))) {
            var_r0 = 0;
        } else {
            *arg1 = sp4;
            var_r0 = 1;
        }
        return var_r0;
    }
    if ((s32) sp0 > (s32) (M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(arg0, s32 *, 0x10))) {
        return 0;
    }
    *arg1 = (u32) sp0;
    return 1;
}

void main_0205a454_usa_m2c(void) {
    target_0205a59c();
}

void main_0205a3c8_usa_m2c(void) {
    target_02057d64(target_02059e60);
}

