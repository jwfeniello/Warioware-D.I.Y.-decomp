/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAndMarkDirtyA ov012_021e68a4_usa_context
#define RestoreSaveDataBufferSlot0_021e6800 ov012_021e6800_usa_context
#define RefreshCapacityDigitsAndMarkDirty ov012_021e68d8_usa_context
#define ReloadSaveAndReturnToMenu ov012_021e6518_usa_context
#define CopyFromSaveDataBuffer target_0202b2ec
#define HideTransferPromptControls target_020387d4
#define ResetCursorAndCheckStack target_021e662c
#define DrawSelectedObjectName_021e7484 target_021e7484
#define UpdateObjectCapacityDigits target_021e85ec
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


 CopyFromSaveDataBuffer();
 HideTransferPromptControls();
 ResetCursorAndCheckStack();
 DrawSelectedObjectName_021e7484();
 UpdateObjectCapacityDigits();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021b5d24;
extern s32 target_021a2ca8;

void RefreshAndMarkDirtyA(void *arg0, s32 arg1) {
    if (target_021a2ca8 == 0) {
        return;
    }
    DrawSelectedObjectName_021e7484((s32) arg0);
    M2C_FIELD(arg1, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg1, u8 *, 0x2C) & ~1) | 1);
}

void RestoreSaveDataBufferSlot0_021e6800(s32 arg0) {
    HideTransferPromptControls((void *) arg0);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&target_021a2d24, &target_021b5d24, 0);
}

void RefreshCapacityDigitsAndMarkDirty(void *arg0, s32 arg1) {
    if (target_021a2ca8 == 0) {
        return;
    }
    UpdateObjectCapacityDigits(arg0);
    M2C_FIELD(arg1, u8 *, 0x2C) = (u8) ((M2C_FIELD(arg1, u8 *, 0x2C) & ~1) | 1);
}

void ReloadSaveAndReturnToMenu(void *arg0) {
    HideTransferPromptControls(arg0);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    CopyFromSaveDataBuffer(&target_021a2d24, &target_021b5d24, 0);
    ResetCursorAndCheckStack(arg0);
}

