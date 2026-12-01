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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02224fc1();
s32 target_02223dd9();
s32 target_02223eb5();
s32 target_02223f8d();
s32 target_02224031();

s32 ov030_02223d38_usa_m2c_sweep_sp2p4_byte(s32 arg0, void *arg1, s32 *arg2, u8 *arg3) {
    u8 *sp0;
    s32 var_r5;
    u32 temp_r0;
    void *temp_r7;

    var_r5 = arg0;
    sp0 = arg3;
    temp_r7 = ((void *)arg1) + 0xC;
    if (target_02224fc1(M2C_FIELD(arg1, u16 *, 0xC)) < 1U) {
        *arg2 += 1;
        return var_r5;
    }
    if (M2C_FIELD(temp_r7, u8 *, 0xF) != 0x11) {
        *arg2 += 1;
        return var_r5;
    }
    if (target_02224031(((void *)arg1) + 0xC) > 0) {
        *arg2 += 1;
        return var_r5;
    }
    temp_r0 = target_02224fc1(M2C_FIELD(temp_r7, u16 *, 6));
    switch (temp_r0) {
    case 0x1010:
        var_r5 = target_02223dd9(var_r5, arg1, arg2, sp0);
        break;
    case 0x2010:
        var_r5 = target_02223eb5(var_r5, arg1, arg2, sp0);
        break;
    case 0x3010:
        var_r5 = target_02223f8d(var_r5, arg1, arg2, sp0);
        break;
    }
    return var_r5;
}

