/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TailCallLocalFunc_021dea7c ov010_021dea7c_usa_m2c
#define CallReleaseSceneResources ov010_021dea70_usa_m2c
#define ExitSceneAndCommitSave_021df6cc ov010_021df6cc_usa_m2c
#define SetSceneDirtyFlag target_020022b0
#define StopSoundAndFreeBuffer target_020061c8
#define CommitSaveWithWorkerSync target_0202c25c
#define ReleaseSceneResources target_021df424
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSceneDirtyFlag();
 StopSoundAndFreeBuffer();
 CommitSaveWithWorkerSync();
 target_021dea88();
 ReleaseSceneResources();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveManagerHigh;

void TailCallLocalFunc_021dea7c(void) {
    target_021dea88();
}

void CallReleaseSceneResources(void) {
    ReleaseSceneResources();
}

void ExitSceneAndCommitSave_021df6cc(void *arg0) {
    M2C_FIELD(&target_0219f010, s32 *, 0xD8) = 0;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    StopSoundAndFreeBuffer(&target_020ca010);
    if (M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

