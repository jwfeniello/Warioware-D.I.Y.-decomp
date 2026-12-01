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


s32 target_0202dde8();
s32 target_0202de40();
s32 target_0202e664();
s32 target_02030964();
s32 target_02030a34();
s32 target_02030fec();

s32 main_02031d24_usa_m2c(s32 arg0) {
    s32 temp_r0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0;
    var_r7 = 0;
    do {
        if ((target_02030964(arg0, var_r7) != 0) && (target_02030a34(arg0, var_r7, 0) != 0)) {
            var_r8 = 1;
            do {
                temp_r0 = target_0202de40((var_r8 * 0x78) + ((var_r7 * 0x2D0) + (arg0 + 0xBB89)));
                var_r8 += 1;
                var_r6 += temp_r0;
            } while (var_r8 < 6);
        }
        var_r7 += 1;
    } while (var_r7 < 0xF);
    return var_r6;
}

s32 main_02031c24_usa_m2c(s32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0;
    var_r7 = 0;
    do {
        if ((target_02030964(arg0, var_r7) != 0) && (arg1 == target_02030fec(arg0, var_r7))) {
            var_r8 = 0;
            do {
                temp_r0 = target_0202e664(arg0 + 0xB104 + (var_r7 * 0x88), var_r8);
                var_r8 += 1;
                var_r6 += temp_r0;
            } while (var_r8 < 4);
        }
        var_r7 += 1;
    } while (var_r7 < 0xF);
    return var_r6;
}

s32 main_02031ca4_usa_m2c(s32 arg0) {
    s32 temp_r0;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0;
    var_r7 = 0;
    do {
        if ((target_02030964(arg0, var_r7) != 0) && (target_02030a34(arg0, var_r7, 0) != 0)) {
            var_r8 = 1;
            do {
                temp_r0 = target_0202dde8((var_r8 * 0x78) + ((var_r7 * 0x2D0) + (arg0 + 0xBB89)));
                var_r8 += 1;
                var_r6 += temp_r0;
            } while (var_r8 < 6);
        }
        var_r7 += 1;
    } while (var_r7 < 0xF);
    return var_r6;
}

