/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneRuntimeFieldsB main_02028350_usa_m2c
#define ResetSceneRuntimeStateB main_020282ac_usa_m2c
#define SetSpriteAnimation1 main_0202854c_usa_m2c
#define CallInitializeSceneRuntime main_02028540_usa_m2c
#define ResetSceneRuntimeStateA main_0202820c_usa_m2c
#define ResetSaveDataAndMarkDirty main_0202876c_usa_m2c
#define ResetSceneRuntimeGlobalsB main_02028198_usa_m2c
#define gCompanyDoor target_021a2b5c
#define gShipShowIntro target_020c0b54
#define ReplaceSceneMode target_02002288
#define InitializeSceneRuntime target_02028050
#define InitSaveDataAndClear target_0202874c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ReplaceSceneMode();
 InitializeSceneRuntime();
 InitSaveDataAndClear();
extern M2C_UNK gShipShowIntro;
extern M2C_UNK gCompanyDoor;
extern M2C_UNK target_021a4d24;

void ResetSceneRuntimeFieldsB(void) {
    M2C_FIELD(&gCompanyDoor, s8 *, 1) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x16) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0) = 0;
    M2C_FIELD(&gShipShowIntro, s16 *, 6) = -1;
    M2C_FIELD(&gCompanyDoor, s16 *, 0x22) = 0;
    M2C_FIELD(&gCompanyDoor, s16 *, 0x1E) = 0;
    M2C_FIELD(&gCompanyDoor, s16 *, 0x20) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x17) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x15) = 0;
    M2C_FIELD(&gCompanyDoor, s16 *, 0x1A) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x11) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 8) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x13) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0x10) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 5) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 0xD) = 0;
}

void ResetSceneRuntimeStateB(void) {
    M2C_FIELD(&gCompanyDoor, s32 *, 0xDC) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xE8) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xF8) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x110) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x114) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x11C) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x124) = 0;
    M2C_FIELD(&gShipShowIntro, s32 *, 0x1C) = 0x78;
    M2C_FIELD(&gShipShowIntro, s32 *, 0x20) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x150) = 0;
}

void SetSpriteAnimation1(void *arg0) {
    ReplaceSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 1);
}

void CallInitializeSceneRuntime(void) {
    InitializeSceneRuntime();
}

void ResetSceneRuntimeStateA(void) {
    M2C_FIELD(&gCompanyDoor, s32 *, 0x8C) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xF4) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xF0) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xEC) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x50) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0xE4) = 0;
    M2C_FIELD(&gShipShowIntro, s32 *, 0xC) = -1;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x88) = 0;
    M2C_FIELD(&gShipShowIntro, s8 *, 3) = 1;
}

void ResetSaveDataAndMarkDirty(void) {
    InitSaveDataAndClear();
    M2C_FIELD(&target_021a4d24, s8 *, 0xB1C) = 1;
    M2C_FIELD(&target_021a4d24, s8 *, 0xB20) = 1;
}

void ResetSceneRuntimeGlobalsB(void) {
    M2C_FIELD(&gCompanyDoor, s32 *, 0x138) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x70) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x130) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x12C) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x68) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x30) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x128) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x64) = 0;
    M2C_FIELD(&gCompanyDoor, s8 *, 7) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x60) = 0;
    M2C_FIELD(&gShipShowIntro, s32 *, 0x18) = 0;
    M2C_FIELD(&gShipShowIntro, s16 *, 8) = 1;
    M2C_FIELD(&gCompanyDoor, s16 *, 0x1C) = 0;
    M2C_FIELD(&gCompanyDoor, s32 *, 0x58) = 0;
}

