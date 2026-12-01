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


 target_02215b6c();
 target_0224b108();
extern M2C_UNK target_022526cc;
extern M2C_UNK target_022526e8;
extern M2C_UNK target_022526fc;
extern s32 target_0224b778();
extern s32 target_0224b7d8();
extern s32 target_0224b8b4();
extern s32 target_0224b974();
extern s32 target_0224bab4();
extern s32 target_0224bb38();
extern s32 target_022568b0;

void ov030_0224b70c_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, s32 arg2, M2C_UNK arg3) {
    if (arg2 != 0) {
        target_0224b108(0x4FD, &target_022526cc);
        M2C_FIELD(&target_022568b0, s32 *, 4) = 1;
        M2C_FIELD(&target_022568b0, s32 *, 8) = 0;
        M2C_FIELD(&target_022568b0, s32 *, 0xC) = 0x1D;
        return;
    }
    M2C_FIELD(&target_022568b0, s32 *, 4) = 1;
    M2C_FIELD(&target_022568b0, s32 *, 8) = 0;
    M2C_FIELD(&target_022568b0, s32 *, 0xC) = 1;
    M2C_FIELD(&target_022568b0, M2C_UNK (**)(M2C_UNK, M2C_UNK, M2C_UNK), 0x14)(arg0, arg1, arg3);
}

u32 ov030_0224bbac_usa_m2c(u32 arg0, u32 arg1) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224bab4(arg1, &sp0);
    if (temp_r0 != 1) {
        target_0224b108(0x5E3, &target_022526fc, temp_r0);
        target_02215b6c(sp0, target_0224bb38(arg0, temp_r0));
    }
    return temp_r0;
}

u32 ov030_0224b920_usa_m2c(s32 arg0, u32 arg1) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224b7d8(arg1, &sp0);
    if (temp_r0 != 0) {
        target_0224b108(0x569, &target_022526e8, temp_r0);
        target_02215b6c(sp0, target_0224b8b4(arg0, temp_r0));
    }
    return temp_r0;
}

void ov030_0224bc04_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_022568b0, s32 *, 4) = 2;
    M2C_FIELD(&target_022568b0, s32 *, 8) = arg0;
    M2C_FIELD(&target_022568b0, s32 *, 0xC) = 0;
}

u32 ov030_0224bb54_usa_m2c(u32 arg0, u32 arg1) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224b974(arg1, &sp0);
    if (temp_r0 != 1) {
        target_0224b108(0x5D3, &target_022526fc, temp_r0);
        target_02215b6c(sp0, target_0224bb38(arg0, temp_r0));
    }
    return temp_r0;
}

u32 ov030_0224b8cc_usa_m2c(u32 arg0) {
    s32 sp0;
    u32 temp_r0;

    temp_r0 = target_0224b778(arg0, &sp0);
    if (temp_r0 != 0) {
        target_0224b108(0x559, &target_022526e8, temp_r0);
        target_02215b6c(sp0, target_0224b8b4(1, temp_r0));
    }
    return temp_r0;
}

