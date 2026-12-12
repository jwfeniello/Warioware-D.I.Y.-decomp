/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteFrame19 ov013_021e1ae4_usa_m2c
#define RestoreSaveDataBufferSlot1 ov013_021e1a04_usa_m2c
#define ExitSceneWithAnimationMode1 ov013_021e1a38_usa_m2c
#define GetSpeedScaledValue ov013_021e2088_usa_m2c
#define ExitSceneAndCommitSave_021e19b8 ov013_021e19b8_usa_m2c
#define SetSpriteAnimation target_02002288
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define CopyFromSaveDataBuffer target_0202b2ec
#define CommitSaveWithWorkerSync target_0202c25c
#define ClearAndInitTrackData target_02031ebc
#define HideTransferPromptControls target_020387d4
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
 RequestSceneMode();
 SetSceneDirtyFlag();
 CopyFromSaveDataBuffer();
 CommitSaveWithWorkerSync();
 ClearAndInitTrackData();
 HideTransferPromptControls();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s8 target_020c0b54;

void SetSpriteFrame19(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x19);
}

void RestoreSaveDataBufferSlot1(void) {
    HideTransferPromptControls();
    CopyFromSaveDataBuffer(&target_021a2d24, &target_021b5d24, 1);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void ExitSceneWithAnimationMode1(void *arg0) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x1C);
    target_021a2c90 = 1;
    target_021a2ca0 = 0;
    target_020c0b54 = 1;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

s32 GetSpeedScaledValue(void) {
    return (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0x101) + 6) * 0x155;
}

void ExitSceneAndCommitSave_021e19b8(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
    ClearAndInitTrackData(&target_021a5d24);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&target_021a2d24);
}

