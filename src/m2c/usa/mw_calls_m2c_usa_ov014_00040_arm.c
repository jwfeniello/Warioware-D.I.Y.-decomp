/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeSceneAndClearFlag ov014_021e1798_usa_m2c
#define ExitToNextScene ov014_021e17bc_usa_m2c
#define RequestSceneModeChange_021e1694 ov014_021e1694_usa_m2c
#define IsSceneModeFlagSet_021e2648 ov014_021e2648_usa_m2c
#define SetSceneModeAndGlobals ov014_021e1718_usa_m2c
#define RestoreSaveDataBufferSlot2 ov014_021e14cc_usa_m2c
#define CommitSceneAndSaveIfDirty ov014_021e15a8_usa_m2c
#define RequestSceneMode target_02002298
#define SetSpriteAnimation target_02002288
#define SetSceneDirtyFlag target_020022b0
#define CopyFromSaveDataBuffer target_0202b2ec
#define CommitSaveWithWorkerSync target_0202c25c
#define ClearBuffer3800_020320d0 target_020320d0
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
 ClearBuffer3800_020320d0();
 HideTransferPromptControls();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2c24;
extern s32 target_021a2c60;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s8 target_020c0b54;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;

void ChangeSceneAndClearFlag(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0x1B);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void ExitToNextScene(void *arg0) {
    SetSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x10), 0x1C);
    target_021a2c90 = 2;
    target_021a2ca0 = 0;
    target_020c0b54 = 1;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void RequestSceneModeChange_021e1694(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 2;
    target_021a2b98 = 7;
    target_021a2c60 = 2;
    target_020c0b55 = 1;
    target_021a2b67 = 0;
    target_020c0b56 = 0;
    target_021a2b68 = 0;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

s32 IsSceneModeFlagSet_021e2648(void) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD(M2C_FIELD(&target_021cad24, void **, 0xB2C), u8 *, 0xE9) != 0) {
        return 1;
    }
    return 0;
}

void SetSceneModeAndGlobals(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 4);
    target_021a2b94 = 2;
    target_021a2b98 = 7;
    target_021a2c60 = 2;
    target_020c0b55 = 0;
    target_021a2b67 = 0;
    target_020c0b56 = 0;
    target_021a2b68 = 0;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
}

void RestoreSaveDataBufferSlot2(void) {
    HideTransferPromptControls();
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&target_021a2d24, &target_021b5d24, 2);
}

void CommitSceneAndSaveIfDirty(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
    ClearBuffer3800_020320d0(&target_021a5d24);
    if (M2C_FIELD(&target_021cad24, u8 *, 0xB08) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&target_021a2d24);
}

