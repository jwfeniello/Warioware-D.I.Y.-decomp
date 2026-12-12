/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeField10_021df9e4 ov001_021df9e4_usa_m2c
#define CallFreeSceneBuffers ov001_021dea6c_usa_m2c
#define CallTerminateAndHalt ov001_021df9f4_usa_m2c
#define Call_0202c25c_021a2d24 ov001_021e010c_usa_m2c
#define SetSceneDirtyFlag target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
#define TerminateAndHalt target_0209bbe4
#define FreeSceneBuffers target_021df56c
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
 CommitSaveWithWorkerSync();
 TerminateAndHalt();
 FreeSceneBuffers();
extern M2C_UNK target_021a2d24;

void FreeField10_021df9e4(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void CallFreeSceneBuffers(void) {
    FreeSceneBuffers();
}

void CallTerminateAndHalt(void) {
    TerminateAndHalt();
}

void Call_0202c25c_021a2d24(void) {
    CommitSaveWithWorkerSync(&target_021a2d24);
}

