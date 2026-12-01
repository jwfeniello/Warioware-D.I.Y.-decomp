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


 target_0207a810();
 target_02093140();
 target_020934dc();
 target_02093954();
 target_0209397c();
 target_02093a10();
 target_02093be4();
 target_02093c68();
 target_02245b94();
 target_02246ff0();
extern M2C_UNK *target_0225586c;
extern M2C_UNK target_022475d4;
extern M2C_UNK target_02256130;
extern M2C_UNK target_02256134;
extern M2C_UNK target_0225614c;
extern M2C_UNK target_0225616c;
s32 target_0207a5f4();
s32 target_0207ae14();
s32 target_02093130();
s32 target_02246fe4();

void ov030_02245f3c_usa_m2c(void) {
    target_02245b94(&target_0225586c);
}

void ov030_02245f80_usa_m2c(void) {
    target_02093c68(&target_02256134);
}

void ov030_02246050_usa_m2c(void) {
    target_0209397c(&target_0225614c, 0, 0);
}

s32 ov030_02245f94_usa_m2c(s32 arg0, s32 arg1) {
    if (target_02093130() == 0) {
        return 0;
    }
    target_02093954(&target_0225614c, &target_02256130, 1);
    target_02093140(&target_0225616c, &target_022475d4, 0, arg1 + 0x2000, 0x2000, arg0);
    target_020934dc(&target_0225616c);
    return 1;
}

void ov030_02245f6c_usa_m2c(void) {
    target_02093be4(&target_02256134);
}

void ov030_02246034_usa_m2c(void) {
    M2C_UNK sp0;

    target_02093a10(&target_0225614c, &sp0, 1);
}

s32 ov030_02246440_usa_m2c(void *arg0, u32 arg1) {
    if ((u32) M2C_FIELD(arg0, u32 *, 0xC) <= arg1) {
        return 1;
    }
    return 0;
}

s32 ov030_02247010_usa_m2c(void *arg0) {
    s32 var_r4;

    var_r4 = target_0207a5f4(2, 1, 0);
    if ((var_r4 >= 0) && (M2C_FIELD(arg0, s32 *, 8) != 0)) {
        target_02246ff0();
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 *, 0x814) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 *, 0x818) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 (**)(s32), 0x810) = target_02246fe4;
        if (target_0207ae14(var_r4, M2C_FIELD(arg0, void **, 0x20)) < 0) {
            target_0207a810(var_r4);
            var_r4 = -1;
        }
    }
    return var_r4;
}

