/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveAndReleaseScene ov002_021e4fa0_usa_m2c
#define CallClearBgFlagAndCallbacks ov002_021e5434_usa_m2c
#define SaveAndCloseScene ov002_021e4e80_usa_m2c
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define SetSpriteAnimation target_02002288
#define SetSceneDirtyFlag target_020022b0
#define ClearBgFlagAndCallbacks target_021e5390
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
 SetSceneDirtyFlag();
 CloseSceneFileAndWaitDevice();
 ClearBgFlagAndCallbacks();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5d24;

void SaveAndReleaseScene(void *arg0) {
    CloseSceneFileAndWaitDevice(&target_021a2d24, &target_021a5d24);
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void CallClearBgFlagAndCallbacks(void) {
    ClearBgFlagAndCallbacks();
}

void SaveAndCloseScene(void *arg0) {
    CloseSceneFileAndWaitDevice(&target_021a2d24, &target_021a5d24);
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x11);
}

