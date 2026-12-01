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


 target_02060b9c();
 target_02060bcc();
extern s8 target_020c49fc;
extern s8 target_020c4a08;
extern s8 target_020c4a14;
extern s8 target_020c4a24;
extern s8 target_020c4a2c;

s32 main_0205ea88_usa_m2c_register(s8 **arg0, void *arg1) {
    s8 **var_r6;
    void *var_r5;
    s8 *var_r4;

    var_r6 = arg0;
    var_r4 = *var_r6;
    var_r5 = arg1;
    target_02060b9c(arg0, var_r4 + 0x210, &target_020c49fc);
    target_02060b9c(var_r6, var_r4 + 0x210, &target_020c4a08);
    target_02060bcc(var_r6, var_r4 + 0x210, M2C_FIELD(var_r4, s32 *, 0x198));
    target_02060b9c(var_r6, var_r4 + 0x210, &target_020c4a14);
    target_02060bcc(var_r6, var_r4 + 0x210, M2C_FIELD(var_r5, s32 *, 0));
    target_02060b9c(var_r6, var_r4 + 0x210, &target_020c4a24);
    target_02060b9c(var_r6, var_r4 + 0x210, M2C_FIELD(var_r5, s8 **, 0x14));
    target_02060b9c(var_r6, var_r4 + 0x210, &target_020c4a2c);
    return 0;
}

