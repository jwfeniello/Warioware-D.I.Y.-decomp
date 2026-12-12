/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneRuntimeFieldsB main_02028350_usa_m2c
#define ResetSceneRuntimeStateB main_020282ac_usa_m2c
#define SetSpriteAnimation1 main_0202854c_usa_m2c
#define CallInitializeSceneRuntime main_02028540_usa_m2c
#define ResetSceneRuntimeStateA main_0202820c_usa_m2c
#define ResetSaveDataAndMarkDirty main_0202876c_usa_m2c
#define ResetSceneRuntimeGlobalsB main_02028198_usa_m2c
#define SetSpriteAnimation target_02002288
#define InitializeSceneRuntime target_02028050
#define InitSaveDataAndClear target_0202874c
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


 SetSpriteAnimation();
 InitializeSceneRuntime();
 InitSaveDataAndClear();
extern M2C_UNK target_020c0b54;
extern M2C_UNK target_021a2b5c;
extern M2C_UNK target_021a4d24;

void ResetSceneRuntimeFieldsB(void) {
    M2C_FIELD(&target_021a2b5c, s8 *, 1) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x16) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0) = 0;
    M2C_FIELD(&target_020c0b54, s16 *, 6) = -1;
    M2C_FIELD(&target_021a2b5c, s16 *, 0x22) = 0;
    M2C_FIELD(&target_021a2b5c, s16 *, 0x1E) = 0;
    M2C_FIELD(&target_021a2b5c, s16 *, 0x20) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x17) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x15) = 0;
    M2C_FIELD(&target_021a2b5c, s16 *, 0x1A) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x11) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 8) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x13) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0x10) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 5) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 0xD) = 0;
}

void ResetSceneRuntimeStateB(void) {
    M2C_FIELD(&target_021a2b5c, s32 *, 0xDC) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xE8) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xF8) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x110) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x114) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x11C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x124) = 0;
    M2C_FIELD(&target_020c0b54, s32 *, 0x1C) = 0x78;
    M2C_FIELD(&target_020c0b54, s32 *, 0x20) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x150) = 0;
}

void SetSpriteAnimation1(void *arg0) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 1);
}

void CallInitializeSceneRuntime(void) {
    InitializeSceneRuntime();
}

void ResetSceneRuntimeStateA(void) {
    M2C_FIELD(&target_021a2b5c, s32 *, 0x8C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xF4) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xF0) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xEC) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x50) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0xE4) = 0;
    M2C_FIELD(&target_020c0b54, s32 *, 0xC) = -1;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x88) = 0;
    M2C_FIELD(&target_020c0b54, s8 *, 3) = 1;
}

void ResetSaveDataAndMarkDirty(void) {
    InitSaveDataAndClear();
    M2C_FIELD(&target_021a4d24, s8 *, 0xB1C) = 1;
    M2C_FIELD(&target_021a4d24, s8 *, 0xB20) = 1;
}

void ResetSceneRuntimeGlobalsB(void) {
    M2C_FIELD(&target_021a2b5c, s32 *, 0x138) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x70) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x130) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x12C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x68) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x30) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x128) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x64) = 0;
    M2C_FIELD(&target_021a2b5c, s8 *, 7) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x60) = 0;
    M2C_FIELD(&target_020c0b54, s32 *, 0x18) = 0;
    M2C_FIELD(&target_020c0b54, s16 *, 8) = 1;
    M2C_FIELD(&target_021a2b5c, s16 *, 0x1C) = 0;
    M2C_FIELD(&target_021a2b5c, s32 *, 0x58) = 0;
}

