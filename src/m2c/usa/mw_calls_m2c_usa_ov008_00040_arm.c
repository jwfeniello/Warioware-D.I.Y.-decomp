/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSaveAndMarkDirty ov008_021e28dc_usa_m2c
#define EnterSceneMode18WithDefaultRecord ov008_021e29ac_usa_m2c
#define EnterSceneMode10WithDefaultRecord ov008_021e2910_usa_m2c
#define RequestSceneModeChange ov008_021e2974_usa_m2c
#define gSaveManagerHigh target_021cad24
#define RequestSceneMode target_02002298
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditColor target_021a2b78
#define gGraphicsColorPage target_021a2bb4
#define SetSceneDirtyFlag target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 RequestSceneMode();
 SetSceneDirtyFlag();
 CommitSaveWithWorkerSync();
extern M2C_UNK target_021a2cd4;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021b5d24;
extern M2C_UNK gSaveManagerHigh;
extern s16 gGraphicsLastTool;
extern s16 gGraphicsEditColor;
extern s32 gGraphicsColorPage;

void CommitSaveAndMarkDirty(void *arg0) {
    if (M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void EnterSceneMode18WithDefaultRecord(void *arg0) {
    gGraphicsLastTool = 1;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    M2C_FIELD(&gSaveManagerHigh, M2C_UNK **, 0xB2C) = &target_021b5d24;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x12);
    M2C_FIELD(&target_021a2cd4, s8 *, 0x1C) = 1;
}

void EnterSceneMode10WithDefaultRecord(void *arg0) {
    gGraphicsLastTool = 1;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    M2C_FIELD(&gSaveManagerHigh, M2C_UNK **, 0xB2C) = &target_021b5d24;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0xA);
    M2C_FIELD(&target_021a2cd4, s8 *, 0x1C) = 1;
}

void RequestSceneModeChange(void *arg0) {
    M2C_FIELD(&gSaveManagerHigh, M2C_UNK **, 0xB2C) = &target_021b5d24;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x10);
    M2C_FIELD(&target_021a2cd4, s8 *, 0x1C) = 1;
}

