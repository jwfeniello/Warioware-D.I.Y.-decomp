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


 target_01ff8364();
 target_02005b84();
 target_02008dec();
 target_0200ea20();
 target_021eb36c();
extern s32 target_021a2c44;

void ov022_021eb314_usa_m2c(s32 arg0) {
    s32 var_r6;
    s32 var_r7;

    var_r7 = 0;
    do {
        target_01ff8364((var_r7 * 0x28) + (arg0 + 0x4230C));
        var_r7 += 1;
    } while (var_r7 < 0xB);
    var_r6 = 0;
    do {
        target_02008dec((var_r6 * 0x14) + (arg0 + 0x424EC));
        var_r6 += 1;
    } while (var_r6 < 0xB);
}

void ov022_021e9dbc_usa_m2c(s32 arg0) {
    s32 var_r1;
    s32 var_r4;

    var_r4 = 0;
    do {
        if (var_r4 < (s32) target_021a2c44) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        target_0200ea20((void *) ((var_r4 * 0x170) + (arg0 + 0x43184)), var_r1);
        var_r4 += 1;
    } while (var_r4 < 4);
}

void ov022_021ea678_usa_m2c(s32 arg0) {
    s32 var_r7;

    target_021eb36c(arg0, 3);
    var_r7 = 0;
    do {
        target_0200ea20((void *) ((var_r7 * 0x170) + (arg0 + 0x43744)), 0);
        var_r7 += 1;
    } while (var_r7 < 4);
}

void ov022_021ea5a0_usa_m2c(s32 arg0) {
    s32 var_r7;

    target_021eb36c(arg0, 4);
    var_r7 = 0;
    do {
        target_0200ea20((void *) ((var_r7 * 0x170) + (arg0 + 0x43744)), 0);
        var_r7 += 1;
    } while (var_r7 < 4);
    target_02005b84(arg0 + 0x411C8, 0x1B9);
}

