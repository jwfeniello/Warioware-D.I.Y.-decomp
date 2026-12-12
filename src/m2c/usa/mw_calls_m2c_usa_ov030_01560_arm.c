/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendWmCommand12 target_0209c270
#define DoNothing_02000b98 target_02000b98
#define gsiMemoryCallbacksSet target_020511e0
#define ReadNvramWord0F target_0209c28c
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


 DoNothing_02000b98();
 gsiMemoryCallbacksSet();
 SendWmCommand12();
 target_0221573c();
 target_02244c54();
 target_02244d3c();
 target_02244e00();
 target_022450a8();
extern M2C_UNK target_02215cc8;
extern M2C_UNK target_02215cdc;
extern M2C_UNK target_02215cf8;
extern M2C_UNK target_02215d10;
extern s32 target_02244dec();
s32 ReadNvramWord0F();
s32 target_02214f28();
s32 target_022159c4();
s32 target_02244e40();
s32 target_02244ea4();

s32 ov030_02244e10_usa_m2c(M2C_UNK arg0) {
    if ((target_02244e40() != 0) && (target_02244ea4(arg0) != 0)) {
        return 1;
    }
    return 0;
}

s32 ov030_02244ea4_usa_m2c(void) {
    if ((target_02244dec() & 8) == 8) {
        return 1;
    }
    return 0;
}

void ov030_02245088_usa_m2c(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    target_022450a8(arg1, arg2, M2C_FIELD(arg0, s32 *, 0x24), 1);
}

void ov030_02244ee8_usa_m2c(u32 *arg0, s32 arg1) {
    target_02244d3c(arg0, arg1, 0xB, 0x1FFFFF);
}

void ov030_02244938_usa_m2c(void) {
    s32 sp0;

    if (ReadNvramWord0F(&sp0) != 0) {
        return;
    }
    if (sp0 == 0xF) {
        return;
    }
    SendWmCommand12(0xF);
}

s32 ov030_02244e78_usa_m2c(void) {
    s32 temp_r0;

    temp_r0 = target_02244dec();
    if (((temp_r0 & 0x10) == 0x10) && ((temp_r0 & 8) != 8)) {
        return 1;
    }
    return 0;
}

s32 ov030_02244cb0_usa_m2c(M2C_UNK arg0) {
    s32 temp_r4;
    s32 var_r4;
    s32 var_r5;

    var_r5 = 0;
    DoNothing_02000b98(0x02000C18);
    temp_r4 = target_02214f28(arg0);
    if (target_022159c4() != 0) {
        target_0221573c(arg0);
        var_r5 = 1;
    }
    if (temp_r4 < 0) {
        if (var_r5 != 0) {
            var_r4 = 2;
        } else {
            var_r4 = 3;
        }
    } else if (var_r5 != 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    gsiMemoryCallbacksSet(&target_02215cc8, &target_02215cf8, &target_02215cdc, &target_02215d10);
    return var_r4;
}

s32 ov030_02244e40_usa_m2c(u32 *arg0) {
    s32 var_r0;

    if (target_02244e00() == 3) {
        if ((target_02244dec(arg0) & 4) == 4) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

void ov030_02244964_usa_m2c(void) {
    SendWmCommand12(1);
}

s32 ov030_02244ec0_usa_m2c(void) {
    if ((target_02244dec() & 0x20) == 0x20) {
        return 1;
    }
    return 0;
}

void ov030_02244c48_usa_m2c(void) {
    target_02244c54();
}

void ov030_02244edc_usa_m2c(void) {
    target_02244e00();
}

