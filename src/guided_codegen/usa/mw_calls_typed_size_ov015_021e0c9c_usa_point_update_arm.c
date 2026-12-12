/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCursorPositionFromTable ov015_021e0c9c_usa_point_update
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define LookupModeTableA target_0202d284
#define IsValidArchiveHeader target_0202da58
#define ClearSceneFlagIfAllowed target_0202ed64
#define CompareGameRecordData target_020308d8
#define IsSceneRecordSlotFree target_02030b08
#define GetMessageString target_0200c3cc
#define GetRuleFrameSizeCategory target_021e19c0
#define GetMenuSlotStatePrimary target_0202a4d8
#define GetBoundedSceneEditorEntry target_021e1a48
#define ReleaseImageBuffer target_01ff8364
#define RequestSceneMode target_02002298
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define ReleaseTileBuffer target_02008dec
#define LoadTileResourceAt target_02008fac
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ResetScrollState target_02017330
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define AllocAndLoadSceneBuffer target_0202b26c
#define FreeSaveDataBuffer target_0202b2c0
#define LoadSaveRecordToBuffer target_0202be60
#define CommitSaveWithWorkerSync target_0202c25c
#define CopyObjectFrameTileRegion target_0202cfec
#define CallInitializeScenePromptControls target_0203566c
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define IncrementCounter target_02039d4c
#define ReleaseWidgetBuffers target_0203b2e8
#define InitCategorySceneDisplay target_021dee74
#define RefreshCategoryTabVisuals target_021dfb9c
#define InitPromptAnimAndPosition target_021e0a70
#define DrawRuleBackgroundPreview target_021e1088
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

struct Data_ReleaseImageBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_RequestSceneMode_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_ReleaseTileBuffer_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_LoadTileResourceAt_arg2 {
    u8 padding_0[4];
    u32 field_4;
    u16 field_8;
};
struct Data_SetSpriteAnimationIndex_arg0 {
    u8 padding_0[120];
    s16 field_78;
};
struct Data_EnableButtonAndRefresh_arg0 {
    u8 padding_0[44];
    u8 field_2c;
    u8 padding_2d[27];
    u32 field_48;
};
struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_SetAnimationCallback_arg0 {
    u8 padding_0[172];
    u32 field_ac;
    u32 field_b0;
    u32 field_b4;
    u32 field_b8;
};
struct Data_MoveWidgetToAbsolutePositionAlt_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
struct Data_ShowControlWithParams_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[188];
    u32 field_cc;
    u32 field_d0;
    u32 field_d4;
    u8 field_d8;
};
struct Data_ResetScrollState_arg0 {
    u8 padding_0[28];
    u32 field_1c;
    u8 padding_20[16];
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u8 padding_3c[12];
    u32 field_48;
    u8 padding_4c[5];
    u8 field_51;
};
struct Data_UpdateScrollWithSpeedButton_arg0 {
    u32 field_0;
    u8 padding_4[8988];
    u32 field_2320;
};
struct Data_Class_CKeyboard {
    u32 field_0;
    u8 padding_4[212];
    u32 field_d8;
};
struct Data_Class_CGTBeit {
    u32 field_0;
    u8 padding_4[12];
    u32 field_10;
    u8 padding_14[36];
    u32 field_38;
    u8 padding_3c[90128];
    u32 field_1604c;
    u8 padding_16050[47696];
    u32 field_21aa0;
    u32 field_21aa4;
    u32 field_21aa8;
};
struct Data_func_ov015_021dfed8_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
struct Data_func_ov015_021e0024_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov015_021e0330_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov015_021e0a70_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
struct Data_func_ov015_021e0c9c_arg0 {
    u8 padding_0[90400];
    u32 field_16120;
    u32 field_16124;
};
struct Data_func_ov015_021e0e1c_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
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
extern s32 target_021a0ad0;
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
extern u8 *target_021c5d24;
s32 LookupModeTableA(s32, s32);
s32 IsValidArchiveHeader(void *);
s32 ClearSceneFlagIfAllowed(M2C_UNK *, s32);
s32 CompareGameRecordData(u8 *, u8 *);
s32 IsSceneRecordSlotFree(void *, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 GetRuleFrameSizeCategory(void *, s32);
u8 GetMenuSlotStatePrimary(M2C_UNK *, s32, s32);
void * GetBoundedSceneEditorEntry(void *);
void ReleaseImageBuffer(struct Data_ReleaseImageBuffer_arg0 *);
void RequestSceneMode(struct Data_RequestSceneMode_arg0 *, s32);
void FreeHeapLocked(void);
void PlaySoundEffect(void *, s32);
void ResetMenuSoundState(void *, s32);
void ReleaseTileBuffer(struct Data_ReleaseTileBuffer_arg0 *);
void LoadTileResourceAt(void *, s32, struct Data_LoadTileResourceAt_arg2 *);
void SetSpriteAnimationIndex(struct Data_SetSpriteAnimationIndex_arg0 *, s16);
void FreeResourceSlot(M2C_UNK *, s32);
void EnableButtonAndRefresh(struct Data_EnableButtonAndRefresh_arg0 *);
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void SetAnimationCallback(struct Data_SetAnimationCallback_arg0 *, s32, s32, s32);
void MoveWidgetToAbsolutePositionAlt(struct Data_MoveWidgetToAbsolutePositionAlt_arg0 *, s16, s32, u16, u8);
void ShowControlWithParams(struct Data_ShowControlWithParams_arg0 *, s32, s32, s32, u8);
void ResetScrollState(struct Data_ResetScrollState_arg0 *);
void SetWidgetByteA6DIfPrimary(M2C_UNK *, s32, s32, s8);
void AllocAndLoadSceneBuffer(void *, void *, s32);
void FreeSaveDataBuffer(void *);
void LoadSaveRecordToBuffer(M2C_UNK *, s32 *, s32, u32, s32);
void CommitSaveWithWorkerSync(M2C_UNK *);
void CopyObjectFrameTileRegion(M2C_UNK *, s32, s32, s32, s32, s32, s32, s32);
void CallInitializeScenePromptControls(void);
void DestroySceneWidgetResources(void);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ConfigurePromptActions_02038290(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void SizePromptToText(void *, void *, s32, s32, u8, s16, s16, s32);
void UpdateSceneLayerScroll(void);
void UpdateScrollWithSpeedButton(struct Data_UpdateScrollWithSpeedButton_arg0 *);
void IncrementCounter(void *, s32);
void ReleaseWidgetBuffers(struct Data_Class_CKeyboard *);
void InitCategorySceneDisplay(struct Data_Class_CGTBeit *);
void RefreshCategoryTabVisuals(struct Data_Class_CGTBeit *);
void InitPromptAnimAndPosition(struct Data_func_ov015_021e0a70_arg0 *);
void DrawRuleBackgroundPreview(void *);
void UpdateRuleFrameControlVisibility(void *);

void SetCursorPositionFromTable(struct Data_func_ov015_021e0c9c_arg0 *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    u32 temp_r1;

    VOL_FIELD(VOL_FIELD(&target_021cad24, void **, 0xB2C), s8 *, 0xA5) = 2;
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams((struct Data_ShowControlWithParams_arg0 *) (&arg0->padding_0[0x6C] + 0x16000), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e3040, u32 *, 0x98);
        point.y = VOL_FIELD(&target_021e3040, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(arg0->field_16120) = point;
    }
}
