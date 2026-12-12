/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndCommitSave_021e0668 ov011_021e0668_usa_m2c_sweep_sp2p4_byte
#define SetSceneDirtyFlag target_020022b0
#define PlaySoundEffectAlt target_02005bb0
#define StopSoundAndFreeBuffer target_020061c8
#define CommitSaveWithWorkerSync target_0202c25c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetSceneDirtyFlag();
 PlaySoundEffectAlt();
 StopSoundAndFreeBuffer();
 CommitSaveWithWorkerSync();
extern M2C_UNK target_020ca010;
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveManagerHigh;

void ExitSceneAndCommitSave_021e0668(void *arg0) {
    StopSoundAndFreeBuffer(&target_020ca010);
    PlaySoundEffectAlt(((void *)arg0) + 0x150C8, 0x10);
    if (M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

