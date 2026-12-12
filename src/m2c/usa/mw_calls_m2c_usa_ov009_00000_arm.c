/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneAndStart ov009_021de9bc_usa_m2c
#define ExitSceneAndCommitSave_021e0044 ov009_021e0044_usa_m2c
#define ForwardToSoundSelectionHandler ov009_021deb10_usa_m2c
#define TailCallLocalFunc_021deb1c ov009_021deb1c_usa_m2c
#define SetSceneDirtyFlag target_020022b0
#define StopSoundAndFreeBuffer target_020061c8
#define CollectUnlockedItems target_020297b0
#define CommitSaveWithWorkerSync target_0202c25c
#define CallInitializeScenePromptControls target_0203566c
#define ReleaseSceneResourceSlots target_021df5ac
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


 SetSceneDirtyFlag();
 StopSoundAndFreeBuffer();
 CollectUnlockedItems();
 CommitSaveWithWorkerSync();
 CallInitializeScenePromptControls();
 target_021deb28();
 ReleaseSceneResourceSlots();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;

void InitSceneAndStart(void *arg0) {
    CollectUnlockedItems(&target_021a2d24);
    M2C_FIELD(&target_0219f010, s32 *, 0xD8) = 0x1E;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 1;
    CallInitializeScenePromptControls(arg0);
    target_021deb28(arg0);
}

void ExitSceneAndCommitSave_021e0044(void *arg0) {
    M2C_FIELD(&target_0219f010, s32 *, 0xD8) = 0;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    StopSoundAndFreeBuffer(&target_020ca010);
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&target_021a2d24);
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void ForwardToSoundSelectionHandler(void) {
    ReleaseSceneResourceSlots();
}

void TailCallLocalFunc_021deb1c(void) {
    target_021deb28();
}

