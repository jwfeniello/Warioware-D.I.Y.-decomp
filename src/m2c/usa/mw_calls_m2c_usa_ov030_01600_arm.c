/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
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


 target_02092cfc();
 OS_CreateThread();
 WakeThreadLocked();
 target_02245260();
 target_02245434();
 target_022455a4();
 target_022455c8();
 target_02245f68();
 target_0224600c();
 target_02246c4c();
extern M2C_UNK target_02251e98;
extern M2C_UNK target_0225584c;
extern M2C_UNK target_02255870;
extern M2C_UNK target_02256130;
s32 target_02244e00();
void target_02245a40();

s32 ov030_02245434_usa_m2c(void) {
    if (target_02244e00() != 0) {
        return 1;
    }
    return 0;
}

void ov030_0224544c_usa_m2c(void) {
    target_02245434();
}

s32 ov030_0224540c_usa_m2c(void) {
    if (target_02244e00() == 1) {
        return 1;
    }
    return 0;
}

void ov030_02245458_usa_m2c(void) {
    target_02245260();
}

void ov030_02245140_usa_m2c(M2C_UNK *arg0, M2C_UNK *arg1, s32 arg2) {
    target_02092cfc(arg0, 0xD, &target_02251e98, arg1, arg2);
}

void ov030_02245598_usa_m2c(void) {
    target_022455a4();
}

s32 ov030_022455a4_usa_m2c(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x20) & 1) == 1) {
        return 1;
    }
    return 0;
}

void ov030_022455bc_usa_m2c(void) {
    target_022455c8();
}

void ov030_022459f8_usa_m2c(M2C_UNK arg0) {
    OS_CreateThread(&target_02255870, target_02245a40, arg0, &target_02256130, 0x800, 0x10);
    WakeThreadLocked(&target_02255870);
}

void ov030_02245a40_usa_m2c(M2C_UNK (*arg0)()) {
    target_02246c4c();
    target_0224600c();
    M2C_FIELD(&target_0225584c, M2C_UNK (**)(s32), 0xC)(M2C_FIELD(&target_0225584c, s32 *, 0x18));
    target_02245f68();
    M2C_FIELD(&target_0225584c, s32 *, 0) = 0;
    arg0();
}

