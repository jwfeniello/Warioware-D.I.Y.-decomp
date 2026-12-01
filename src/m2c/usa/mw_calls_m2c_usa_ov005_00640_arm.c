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


 target_020263b8();
 target_0202c25c();
 target_021ffffc();
 target_02200088();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;
s32 target_02026428();

s32 ov005_021fc5f8_usa_m2c(M2C_UNK arg0, s32 arg1) {
    target_020263b8();
    target_021ffffc(arg0);
    target_020263b8();
    if ((arg1 != 0) || (target_02026428() != 0)) {
        target_02200088(arg0);
        M2C_FIELD(&target_021cad24, u8 *, 0xB08) = 1U;
    }
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        target_0202c25c(&target_021a2d24);
    }
    return 2;
}

