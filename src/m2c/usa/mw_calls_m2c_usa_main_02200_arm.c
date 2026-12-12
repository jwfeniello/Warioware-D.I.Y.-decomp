/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiMemoryCallbacksSet main_020511e0_usa_m2c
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


 target_02050140();
 target_02050544();
 target_02050664();
 target_02051b48();
extern M2C_UNK target_021cca7c;
extern M2C_UNK target_021ccb78;
extern M2C_UNK target_021ccb7c;
extern M2C_UNK target_021ccb84;
extern s32 target_02051608();

void main_020512c0_usa_m2c(void) {
    target_02050140(M2C_FIELD(&target_021ccb78, s32 *, 0), &target_021ccb84, M2C_FIELD(&target_021ccb78, s32 *, 0x4C), 0, &target_021ccb7c, 8);
    M2C_FIELD(&target_021ccb78, u32 *, 0x50) = target_02050664();
}

void main_02051614_usa_m2c(void) {
    target_02050544(target_02051608() + 0x10);
}

void gsiMemoryCallbacksSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(&target_021cca7c, s32 *, 8) = arg0;
    M2C_FIELD(&target_021cca7c, s32 *, 0xC) = arg1;
    M2C_FIELD(&target_021cca7c, s32 *, 0x10) = arg2;
    M2C_FIELD(&target_021cca7c, s32 *, 0x14) = arg3;
}

void main_02051b3c_usa_m2c(void) {
    target_02051b48();
}

