/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndCommitSave_021e0668 ov011_021e0668_usa_m2c_sweep_sp2p4_byte
#define SetSceneDirtyFlag target_020022b0
#define PlaySoundEffectAlt target_02005bb0
#define StopSoundAndFreeBuffer target_020061c8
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetSceneDirtyFlag();
 PlaySoundEffectAlt();
 StopSoundAndFreeBuffer();
 CommitSaveWithWorkerSync();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021cad24;

void ExitSceneAndCommitSave_021e0668(void *arg0) {
    StopSoundAndFreeBuffer(&target_020ca010);
    PlaySoundEffectAlt(((void *)arg0) + 0x150C8, 0x10);
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&target_021a2d24);
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

