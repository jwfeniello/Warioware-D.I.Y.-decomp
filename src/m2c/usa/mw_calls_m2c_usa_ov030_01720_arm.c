/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define MemFill32_0209561c target_0209561c
#define Strlen_020a6724 target_020a6724
#define StringToInt target_02248ab4
#define IntToString target_02248b4c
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


 target_02076534();
 target_02092cfc();
 target_0209397c();
 OS_LockMutex();
 OS_UnlockMutex();
 MemFill32_0209561c();
 Strlen_020a6724();
 target_020a6778();
 target_02222774();
 target_022472b8();
 StringToInt();
 IntToString();
 target_02249968();
 target_0224a5cc();
 target_0224a5e0();
 target_0224b108();
 target_0224b220();
extern M2C_UNK target_022520f0;
extern M2C_UNK target_02252310;
extern M2C_UNK target_02256880;
extern M2C_UNK target_02256898;
extern s32 target_022566b0;
extern s32 target_022566b8;
extern s32 target_0225687c;
extern s32 target_022568b0;
s32 target_02215b50();
s32 target_02246b44();

void ov030_0224a668_usa_m2c(void) {
    OS_LockMutex(&target_02256880);
    target_0225687c = 0;
    OS_UnlockMutex(&target_02256880);
}

void ov030_0224a694_usa_m2c(M2C_UNK arg0) {
    target_0209397c(arg0, 0, 0);
}

s32 ov030_02249d3c_usa_m2c(s32 *arg0, s32 arg1) {
    s32 temp_r0;

    target_0224a5cc();
    temp_r0 = target_02246b44(arg1);
    *arg0 = temp_r0;
    target_022566b8 = temp_r0;
    target_0224a5e0();
    if ((s32) *arg0 >= 0) {
        return 1;
    }
    target_02249968(arg0, arg1);
    target_022566b0 = 3;
    return 0;
}

void ov030_02249614_usa_m2c(M2C_UNK arg0) {
    target_02092cfc(arg0, 0x21, &target_022520f0, 3, 1);
}

void ov030_0224a5cc_usa_m2c(void) {
    OS_LockMutex(&target_02256898);
}

void ov030_0224a2a0_usa_m2c(void) {
    target_022472b8();
}

s32 ov030_0224a620_usa_m2c(void) {
    s32 var_r4;

    OS_LockMutex(&target_02256880);
    if (target_0225687c == 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    if (var_r4 != 0) {
        target_0225687c = 1;
    }
    OS_UnlockMutex(&target_02256880);
    return var_r4;
}

void ov030_0224a5e0_usa_m2c(void) {
    OS_UnlockMutex(&target_02256898);
}

void ov030_0224a708_usa_m2c(void) {
    Strlen_020a6724();
}

void ov030_0224a720_usa_m2c(s32 *arg0, s32 arg1) {
    MemFill32_0209561c(arg0, 0, arg1);
}

void ov030_0224a714_usa_m2c(void) {
    target_020a6778();
}

void ov030_0224a74c_usa_m2c(void) {
    StringToInt();
}

void ov030_0224a758_usa_m2c(void) {
    IntToString();
}

s32 ov030_0224aa14_usa_m2c(void) {
    if (target_02215b50() != 0) {
        return 3;
    }
    return M2C_FIELD(&target_022568b0, s32 *, 4);
}

s32 ov030_0224a99c_usa_m2c(void) {
    if (M2C_FIELD(&target_022568b0, s32 *, 4) == 0) {
        target_0224b108(0x10B, &target_02252310);
        return 0x13;
    }
    M2C_FIELD(&target_022568b0, s32 *, 4) = 0;
    target_02222774();
    target_02076534(M2C_FIELD(&target_022568b0, s32 *, 0));
    target_0224b220();
    return 0;
}

s32 ov030_0224aa34_usa_m2c(void) {
    return M2C_FIELD(&target_022568b0, s32 *, 0xC);
}

