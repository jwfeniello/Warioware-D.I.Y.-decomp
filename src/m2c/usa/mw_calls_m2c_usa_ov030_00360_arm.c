/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillWords_02095524 target_02095524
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


 target_0207424c();
 target_02092cfc();
 FillWords_02095524();
 target_02215c0c();
 target_022197a0();
 target_0221cb50();
 target_02220f80();
 target_02220ff4();
 target_022216bc();
M2C_UNK ** target_02221b20();
extern M2C_UNK target_022216b8;
extern M2C_UNK target_0225084c;
extern M2C_UNK target_02250898;
extern M2C_UNK target_022508a0;
extern M2C_UNK target_022508ac;
extern M2C_UNK target_022508b8;
extern M2C_UNK target_022508d8;
extern u8 target_02252a5c;
s32 target_0206c9dc();
s32 target_0206f188();
s32 target_02070474();
s32 target_02219704();

s32 ov030_0221d13c_usa_m2c(void *arg0) {
    M2C_UNK **temp_r4;
    s32 temp_r0;
    s32 var_r6;

    if (M2C_FIELD(arg0, u8 *, 0) == 0) {
        temp_r4 = target_02221b20();
        target_0207424c(M2C_FIELD(temp_r4, s32 *, 0xE4), target_0206f188(M2C_FIELD(arg0, s32 *, 4), 0, 0), M2C_FIELD(arg0, u16 *, 2), M2C_FIELD(arg0, s32 *, 8));
        if (target_02220ff4() != 0) {
            return 2;
        }
    }
    var_r6 = 0;
loop_4:
    temp_r0 = target_02070474(target_0206c9dc(*M2C_FIELD(target_02221b20(), s32 **, 4)), M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, u8 *, 0), &target_022216b8, target_022216bc, arg0);
    if (temp_r0 == 0) {
        return temp_r0;
    }
    if (temp_r0 != 3) {
        return temp_r0;
    }
    var_r6 += 1;
    if (var_r6 >= 5) {
        return temp_r0;
    }
    goto loop_4;
}

void ov030_0221cde8_usa_m2c(M2C_UNK *arg0, s32 arg1, s32 arg2, s32 arg3) {
    target_02092cfc(arg0, 0x100, &target_022508d8, &target_022508b8, 3, &target_02250898, arg1, arg2, arg2, &target_022508a0, arg3, &target_022508ac, &target_02250898);
}

void ov030_0221fb54_usa_m2c(void) {
    M2C_UNK **temp_r5;
    M2C_UNK var_r6;
    M2C_UNK var_r7;
    s32 temp_r4;

    target_022197a0(1, &target_0225084c, 0);
    if (target_02220f80() != 0) {
        return;
    }
    target_0221cb50();
    if (M2C_FIELD(target_02221b20(), s32 *, 0x20C) != 0) {
        var_r6 = 1;
    } else if (M2C_FIELD(target_02221b20(), u8 *, 0x15) == 2) {
        var_r6 = 1;
    } else {
        var_r6 = 0;
    }
    if (M2C_FIELD(target_02221b20(), s32 *, 0x20C) == 0) {
        var_r7 = 1;
    } else {
        var_r7 = 0;
    }
    temp_r5 = target_02221b20();
    temp_r4 = target_02219704(M2C_FIELD(target_02221b20(), s32 *, 0x20C));
    M2C_FIELD(temp_r5, M2C_UNK (**)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32), 0x464)(0, 1, var_r7, var_r6, temp_r4, M2C_FIELD(target_02221b20(), s32 *, 0x468));
    M2C_FIELD(target_02221b20(), s8 *, 0x1A9) = 0;
}

void ov030_022208bc_usa_m2c(void) {
    s32 temp_r1;
    s32 var_r6;
    u8 *var_r7;

    var_r6 = 0;
    var_r7 = &target_02252a5c;
    do {
        temp_r1 = M2C_FIELD(var_r7, s32 *, 4);
        if (temp_r1 != 0) {
            target_02215c0c(4, temp_r1, 0);
        }
        var_r6 += 1;
        var_r7 += 0xC;
    } while (var_r6 < 0x9A);
    FillWords_02095524(0, &target_02252a5c, 0x738);
}

