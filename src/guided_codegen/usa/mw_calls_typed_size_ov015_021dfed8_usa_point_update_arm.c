/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndResetCursorI ov015_021dfed8_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define LookupModeTableA target_0202d284_a4
#define IsSceneRecordSlotFree target_02030b08_a3
#define IsValidArchiveHeader target_0202da58
#define ClearSceneFlagIfAllowed target_0202ed64
#define CopyObjectFrameTiles target_0202fd88
#define GetRuleFrameSizeCategory target_021e19c0
#define GetMenuSlotStatePrimary target_0202a4d8
#define SetAnimationActive target_0200ee2c_a6
#define FreeSaveDataBuffer target_0202b2c0_a4
#define CallInitializeScenePromptControls target_0203566c_a1
#define DrawSpriteText_0203753c target_0203753c_a4
#define WriteEditedText_0203b55c target_0203b55c_a4
#define RenderRulePreviewLayers target_021e1860_a2
#define GetRuleFrameEntry target_021e1a2c
#define GetBoundedSceneEditorEntry target_021e1a48
#define ReleaseImageBuffer target_01ff8364
#define RequestSceneMode target_02002298
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define ReleaseTileBuffer target_02008dec
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define EnableButtonAndRefresh target_0200e47c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define AllocAndLoadSceneBuffer target_0202b26c
#define LoadSaveRecordToBuffer target_0202be60
#define CommitSaveWithWorkerSync target_0202c25c
#define CopyObjectFrameTileRegion target_0202cfec
#define MarkRuleFrameSelected target_020307e8
#define DestroySceneWidgetResources target_02035ad4
#define DrawSpriteText_0203779c target_0203779c
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define IncrementCounter target_02039d4c
#define ReleaseWidgetBuffers target_0203b2e8
#define InitCategorySceneDisplay target_021dee74
#define RefreshCategoryTabVisuals target_021dfb9c
#define DrawSceneEditTextLabels_021e0d18 target_021e0d18
#define DrawRuleBackgroundPreview target_021e1088
#define RefreshRuleFrameIcons target_021e13f8
#define UpdateRuleFrameControlVisibility target_021e1954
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e3040;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 *target_021cb850;
extern s32 target_020c0b68;
extern s32 target_020c0b6c;
extern s32 target_020c0b70;
extern s32 target_020c0b74;
extern s32 target_021a0a38;
extern s32 target_021a2760;
extern s32 target_021a2b8c;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c30;
extern s32 target_021a2c38;
extern s32 target_021a2c44;
extern s32 target_021a2c54;
extern s32 target_021a2c6c;
extern s32 target_021a2c70;
extern s32 target_021a2c78;
extern s32 target_021a2c80;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s32 target_021a2cac;
extern s32 target_021a2d24;
extern s32 target_021b5d24;
extern s32 target_021cb86c;
extern s8 target_021a2b63;
s32  LookupModeTableA(s32, s32, s32, s32);
s32  IsSceneRecordSlotFree(void *, s32, s32);
s32 IsValidArchiveHeader(void *);
s32 ClearSceneFlagIfAllowed(M2C_UNK *, s32);
s32 CopyObjectFrameTiles(void *, s32, s32, s32, s32);
u32 GetRuleFrameSizeCategory(void *, s32);
u8 GetMenuSlotStatePrimary(M2C_UNK *, s32, s32);
void  target_02005f8c_a4(void *, s32, s32, s32);
void  SetAnimationActive(void *, s32, s32, s32, s32, s32);
void  FreeSaveDataBuffer(void *, s32, s32, s32);
void  CallInitializeScenePromptControls(s32);
void  DrawSpriteText_0203753c(s32, M2C_UNK *, s32, s32);
void  WriteEditedText_0203b55c(void *, u8 *, s32, s32);
void  RenderRulePreviewLayers(s32, s32);
void * GetRuleFrameEntry(void *, s32);
void * GetBoundedSceneEditorEntry(void *);
void ReleaseImageBuffer(void *);
void RequestSceneMode(void *, s32);
void FreeHeapLocked(void);
void PlaySoundEffect(void *, s32);
void ResetMenuSoundState(void *, s32);
void ReleaseTileBuffer(void *);
void SetSpriteAnimationIndex(void *, s16);
void FreeResourceSlot(M2C_UNK *, s32);
void EnableButtonAndRefresh(void *);
void target_0200ee2c(void *, s32);
void SetAnimationCallback(void *, s32, s32, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void RestartControlAnimation(void *, u16);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SetWidgetByteA6DIfPrimary(M2C_UNK *, s32, s32, s8);
void AllocAndLoadSceneBuffer(void *, void *, s32);
void LoadSaveRecordToBuffer(M2C_UNK *, s32 *, s32, u32, s32);
void CommitSaveWithWorkerSync(M2C_UNK *);
void CopyObjectFrameTileRegion(M2C_UNK *, s32, s32, s32, s32, s32, s32, s32);
void MarkRuleFrameSelected(void *, s32);
void DestroySceneWidgetResources(void);
void DrawSpriteText_0203779c(void *, s8 *, M2C_UNK *, s32, s32, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void UpdateSceneLayerScroll(void);
void UpdateScrollWithSpeedButton(void *);
void IncrementCounter(void *, s32);
void ReleaseWidgetBuffers(void *);
void target_0203b55c(void *, u8 *, s32);
void InitCategorySceneDisplay(void *);
void RefreshCategoryTabVisuals(void *);
void DrawSceneEditTextLabels_021e0d18(void *);
void DrawRuleBackgroundPreview(void *);
void RefreshRuleFrameIcons(void *);
void UpdateRuleFrameControlVisibility(void *);

void ActivateButtonAndResetCursorI(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x1606C, 2, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, s32 *, 0x50);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x54) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x16120)) = point;
    }
}
