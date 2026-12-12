/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveAndReleaseScene ov002_021e4fa0_usa_m2c
#define CallClearBgFlagAndCallbacks ov002_021e5434_usa_m2c
#define SaveAndCloseScene ov002_021e4e80_usa_m2c
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define gSaveManager target_021a2d24
#define SetSpriteAnimation target_02002288
#define SetSceneDirtyFlag target_020022b0
#define ClearBgFlagAndCallbacks target_021e5390
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSpriteAnimation();
 SetSceneDirtyFlag();
 CloseSceneFileAndWaitDevice();
 ClearBgFlagAndCallbacks();
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021a5d24;

void SaveAndReleaseScene(void *arg0) {
    CloseSceneFileAndWaitDevice(&gSaveManager, &target_021a5d24);
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void CallClearBgFlagAndCallbacks(void) {
    ClearBgFlagAndCallbacks();
}

void SaveAndCloseScene(void *arg0) {
    CloseSceneFileAndWaitDevice(&gSaveManager, &target_021a5d24);
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x11);
}

