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
 target_02026438();
 target_02026594();
 target_020265b0();
 target_02026604();
 target_0202e3f8_a1000();
 target_020956d8();
 target_021de888();
 target_021eff84();
 target_02201504();
 target_022015f0();
extern M2C_UNK target_021a2d80;
extern M2C_UNK target_021a2dc0;
extern M2C_UNK target_021a2dcc;
extern M2C_UNK target_021a3024;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02204fa0;
extern u8 *target_021a2b90;
s32 target_0202e47c_a1001();
s32 target_0202e4f4_a1002();
s32 target_0202e578_a1003();
s32 target_02203be4_a1004();



s32 ov005_022026a0_eur_family(s32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r4;
    s32 var_r5;

    var_r4 = 0;
    var_r5 = 0;
    temp_r0 = target_02203be4_a1004(arg0, arg1, 0);
    switch (arg1) {
    case 2:
        var_r4 = temp_r0;
        break;
    case 0:
        var_r4 = temp_r0;
        break;
    case 1:
        var_r4 = temp_r0;
        break;
    }
    target_0202e3f8_a1000(var_r4);
    if (var_r4 != 0) {
        if ((target_0202e578_a1003(var_r4) != 0) && (target_0202e47c_a1001(var_r4, arg0 + 0x4c600) != 0) && (target_0202e4f4_a1002(var_r4, arg0 + 0x3ab34) != 0)) {
            var_r5 = 1;
        } else {
            var_r5 = 0;
        }
    }
    return var_r5;
}
