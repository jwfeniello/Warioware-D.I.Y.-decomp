/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSaveAndMarkDirty ov008_021e28dc_usa_m2c
#define EnterSceneMode18WithDefaultRecord ov008_021e29ac_usa_m2c
#define EnterSceneMode10WithDefaultRecord ov008_021e2910_usa_m2c
#define RequestSceneModeChange ov008_021e2974_usa_m2c
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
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


 RequestSceneMode();
 SetSceneDirtyFlag();
 CommitSaveWithWorkerSync();
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 target_021a2bb4;

void CommitSaveAndMarkDirty(void *arg0) {
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&target_021a2d24);
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void EnterSceneMode18WithDefaultRecord(void *arg0) {
    target_020c0b5c = 1;
    target_021a2b78 = 0;
    target_021a2bb4 = 0;
    M2C_FIELD(&target_021cad24, M2C_UNK **, 0xB2C) = &target_021b5d24;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x12);
    M2C_FIELD(&target_021a2cd4, s8 *, 0x1C) = 1;
}

void EnterSceneMode10WithDefaultRecord(void *arg0) {
    target_020c0b5c = 1;
    target_021a2b78 = 0;
    target_021a2bb4 = 0;
    M2C_FIELD(&target_021cad24, M2C_UNK **, 0xB2C) = &target_021b5d24;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0xA);
    M2C_FIELD(&target_021a2cd4, s8 *, 0x1C) = 1;
}

void RequestSceneModeChange(void *arg0) {
    M2C_FIELD(&target_021cad24, M2C_UNK **, 0xB2C) = &target_021b5d24;
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x10);
    M2C_FIELD(&target_021a2cd4, s8 *, 0x1C) = 1;
}

