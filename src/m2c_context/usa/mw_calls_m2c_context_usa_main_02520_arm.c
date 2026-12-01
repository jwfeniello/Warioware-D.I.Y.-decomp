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


 target_0206620c();
extern s32 target_02065864();
extern s32 target_02065b74();
extern s32 target_02065e90();

s32 main_020662d4_usa_context(void **arg0, void *arg1) {
    s32 temp_r2;
    s32 var_r4;

    temp_r2 = M2C_FIELD(arg1, s32 *, 0);
    var_r4 = 0;
    if (temp_r2 == 0x64) {
        return 3;
    }
    if (temp_r2 != 0x69) {
        if (M2C_FIELD(arg1, s32 *, 4) != 0) {
            var_r4 = target_02065864(arg0, arg1);
        } else {
            var_r4 = target_02065b74(arg0, arg1);
        }
    }
    if ((var_r4 == 0) && (M2C_FIELD(arg1, s32 *, 0) == 0x69)) {
        var_r4 = target_02065e90(arg0, arg1);
        target_0206620c(arg0, arg1);
    }
    return var_r4;
}

