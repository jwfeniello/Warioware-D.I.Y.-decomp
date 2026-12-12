/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTextEditorSceneFrame ov008_021deca4_usa_embedded_dispatch
#define UpdatePaletteScrollAnimation target_020378f8
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define IncrementCounter target_02039d4c
#define CheckFileExistsWhenIdle target_0200604c
#define GetSpriteShapeSizeIndex target_02007eb0
#define IsValidArchiveHeader target_0202da58
#define IsStorageFlag2Clear target_02039df4
#define GetMessageString target_0200c3cc
#define DestructImageBufferC target_02008c44
#define ReleaseImageBuffer target_01ff8364
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define LoadSceneResourceDefault target_02007a58
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define CopyTilemap target_02008fe0
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define UpdateAnimationTimer target_0200d814
#define PushControlAnimationKeyframe target_0200d840
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define LoadSaveRecordToBuffer target_0202be60
#define CommitSaveWithWorkerSync target_0202c25c
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawEditorPromptBackground target_02038ca0
#define InitSceneMessageWindow target_02038de4
#define ReleaseWidgetBuffers target_0203b2e8
#define StartRecordPanelSlide target_021e2464
#define RenderRecordSlotPreviews target_021e2c6c
#define RefreshSelectedRecordPreview target_021e2d8c
#define UpdateRecordSlotActions target_021e2f18
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
#define LoadRecordSlotArchives target_021e3578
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e37bc;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021e56d0;
extern M2C_UNK target_021e56dc;
extern M2C_UNK target_021e56f4;
extern M2C_UNK target_021e5700;
extern M2C_UNK target_021e5da6;
extern M2C_UNK target_021e5da8;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2bec;
extern s32 target_021a2bf0;
extern s32 target_021a2c34;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021e63a4;
extern s32 target_021e63b0;
extern s32 target_021e63d0;
extern s32 target_021e63f0;
extern s32 target_021e6400;
extern s32 target_021e6410;
extern s32 target_021e6434;
extern s32 target_021e64c4;
extern s32 target_021e64d4;
extern s32 target_021e6514;
extern s32 target_021e6524;
extern "C" s32 CheckFileExistsWhenIdle(void *, s32);
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" s32 IsValidArchiveHeader(void *);
extern "C" s32 IsStorageFlag2Clear(void);
extern "C" s8 * GetMessageString(M2C_UNK *, s32);
extern "C" void * DestructImageBufferC(void *);
extern "C" void ReleaseImageBuffer(void *);
extern "C" void LoadTwoResources(M2C_UNK *);
extern "C" void FreeHeapLocked(void);
extern "C" void DestructSceneBase(void *);
extern "C" void ApplyDisplaySettings(void);
extern "C" void ApplySpriteIfEnabled(void *, s32);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void PlaySoundEffectAlt(void *, s32);
extern "C" void StartScreenFadeOnce(void *, s32);
extern "C" void ResetMenuSoundState(void *, s32);
extern "C" void LoadSceneResourceDefault(s32, M2C_UNK *, s32);
extern "C" void LoadBgPaletteSlot(s32, s32);
extern "C" void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
extern "C" void ConstructSceneControlBase(void *);
extern "C" void ReleaseTileBuffer(void *);
extern "C" void FillTilemapRange(void *, u16);
extern "C" void CopyTilemap(void *, s32, s32, void *);
extern "C" void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void UpdateAnimationTimer(void *);
extern "C" void PushControlAnimationKeyframe(void *, s32);
extern "C" void EnableButtonAndRefresh(void *);
extern "C" void CloseControlIfOpen(void *);
extern "C" void SetWidgetPosition(void *, s16, s16);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetAnimationActive(void *, s32);
extern "C" void SetControlPositionAndRefresh(void *, s16, s16);
extern "C" void MoveControlToControl(void *, void *);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
extern "C" void RestartControlAnimation(void *, u16);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void ShowControlWithParams(void *, s32, s32, s32, u8);
extern "C" void LoadSaveRecordToBuffer(M2C_UNK *, s32 *, s32, u32, s32);
extern "C" void CommitSaveWithWorkerSync(M2C_UNK *);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void UpdatePaletteScrollAnimation(void *, s32, s32);
extern "C" void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
extern "C" void DrawEditorPromptBackground(void *, void *, s32);
extern "C" void UpdateSceneLayerScroll(void);
extern "C" void UpdateScrollWithSpeedButton(void *);
extern "C" void InitSceneMessageWindow(void *, s32);
extern "C" void IncrementCounter(void *, s32);
extern "C" void ReleaseWidgetBuffers(void *);
extern "C" void StartRecordPanelSlide(void *);
extern "C" void RenderRecordSlotPreviews(void *);
extern "C" void RefreshSelectedRecordPreview(void *);
extern "C" void UpdateRecordSlotActions(void *);
extern "C" void FocusSelectedRecordSlot(void *);
extern "C" void DrawRecordSlotEntry(void *);
extern "C" void LoadRecordSlotArchives(void *);


struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void UpdateTextEditorSceneFrame(void *arg0) {
    UpdateSceneLayerScroll();
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    UpdateScrollWithSpeedButton(arg0);
    UpdatePaletteScrollAnimation(arg0, 0x20, M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x24ABC) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    IncrementCounter(arg0, target_021a2c34);
}