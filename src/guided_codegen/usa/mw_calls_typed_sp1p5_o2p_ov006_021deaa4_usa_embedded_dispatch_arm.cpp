/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateProfileSceneMic ov006_021deaa4_usa_embedded_dispatch
#define UpdateMenuTextScroll target_020437b0
#define UpdateMicPitchLevel target_02018410
#define StartAnimationAndSetFrame_021e136c target_021e136c
#define GetRuleFrameEntry target_021e1a2c
#define ShowRecordScenePrompt_021e209c target_021e209c
#define PickRandomSceneVariant_021e20ac target_021e20ac
#define ConfigureMenuDisplayMode target_021e20bc
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define GetArrayElement16 target_02088374
#define GetMessageString target_0200c3cc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SeekControlAnimationToEnd target_0200e360
#define ReleaseImageBuffer target_01ff8364
#define LoadTwoResources target_0200136c
#define RequestSceneMode target_02002298
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define LoadBackgroundDefault target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTileBuffer target_02008d08
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
#define RestartControlAnimation target_0200f274
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define InitMicSampler target_02018318
#define OpenFileOrPanic target_02018384
#define CommitSaveWithWorkerSync target_0202c25c
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSelectionPromptLayout target_02038880
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define InitSceneFadeAnimation target_02039948
#define PickRandomMessageFromBank55 target_0203a7c8
#define InitializeNameKeyboardLayout target_0203ac8c
#define ReleaseWidgetBuffers target_0203b2e8
#define OpenTextInputEditor target_0203b350
#define WriteEditedText_0203b55c target_0203b55c
#define OpenTextEditorField target_0203cd4c
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define SetMenuMessageTextExpanded target_02043ae4
#define ReleaseSceneResources_021df3d4 target_021df3d4
#define SetProfileControlsVisibility target_021e0dd8
#define ActivateSceneTextEditor target_021e1070
#define DrawThreeSpriteLabels target_021e1110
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
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e17a0;
extern s32 target_020ca010;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 StartAnimationAndSetFrame_021e136c;
extern s32 target_021e13ac;
extern s32 target_021e146c;
extern s32 GetRuleFrameEntry;
extern s32 target_021e1aec;
extern s32 target_021e1da4;
extern s32 target_021e1ea4;
extern s32 target_021e2064;
extern s32 target_021e2074;
extern s32 target_021e2080;
extern s32 target_021e208c;
extern s32 ShowRecordScenePrompt_021e209c;
extern s32 PickRandomSceneVariant_021e20ac;
extern s32 ConfigureMenuDisplayMode;
extern s32 target_021e20cc;
extern s32 target_021e20d8;
extern s32 target_021e20e4;
extern s32 target_021e20f0;
extern s32 target_021e2104;
extern s32 target_021e2118;
extern s32 Thunk_DestructMusicArrangeScene_021e212c;
extern s32 target_021e2148;
extern u8 target_021a2d4c;
extern u8 target_021a2d5f;
extern "C" s32 LoadCanvasCharFileWithFormat(void *, M2C_UNK *, s32, s32);
extern "C" s32 CheckFileExistsWhenIdle(void *, s32);
extern "C" s32 GetArrayElement16(void *, u32);
extern "C" s8 * GetMessageString(M2C_UNK *, s32);
extern "C" u32 * LoadAndRegisterPaletteFile(void *, M2C_UNK *, s32);
extern "C" u32 * LoadAndRegisterTextureFile(void *, M2C_UNK *, s32);
extern "C" u32 SeekControlAnimationToEnd(void *);
extern "C" u8 UpdateMenuTextScroll(void *);
extern "C" void ReleaseImageBuffer(void *);
extern "C" void LoadTwoResources(M2C_UNK *);
extern "C" void RequestSceneMode(void *, s32);
extern "C" void FreeHeapLocked(void);
extern "C" void DestructSceneBase(void *);
extern "C" void ApplyDisplaySettings(void);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void StartScreenFadeOnce(void *, s32);
extern "C" void ResetMenuSoundState(void *, s32);
extern "C" void LoadBackgroundDefault(M2C_UNK *, s32, M2C_UNK *, s32);
extern "C" void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
extern "C" void AllocateTileBuffer(void *, u32);
extern "C" void ReleaseTileBuffer(void *);
extern "C" void FillTilemapRange(void *, u16);
extern "C" void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
extern "C" void ResetBackgroundLayers(M2C_UNK *);
extern "C" void ReloadBackgroundPalettes(M2C_UNK *);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void LoadSceneCharResource(s32, M2C_UNK *, s32, s32);
extern "C" void LoadMessageBank(M2C_UNK *, s32);
extern "C" void FreeResourceSlot(M2C_UNK *, s32);
extern "C" void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
extern "C" void UpdateAnimationTimer(void *);
extern "C" void CloseControlIfOpen(void *);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SaveWidgetPositionAndReset(void *);
extern "C" void RestartControlAnimation(void *, u16);
extern "C" void AttachChildToVector_02010eb0(void *, void *);
extern "C" void AttachSpriteWidgetToVector(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
extern "C" void SetSpriteAnimParams(void *, s32, s32, s32);
extern "C" void ShowControlWithParams(void *, s32, s32, s32, u8);
extern "C" void InitMicSampler(void *);
extern "C" void OpenFileOrPanic(void *);
extern "C" void UpdateMicPitchLevel(void *);
extern "C" void CommitSaveWithWorkerSync(M2C_UNK *);
extern "C" void InitializeScenePromptControls(void *);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
extern "C" void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
extern "C" void SetSelectionPromptLayout(void *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
extern "C" void DrawPromptText(M2C_UNK *, void *, s8 *);
extern "C" void ClearTopScreenTilemap(void *);
extern "C" void InitSceneFadeAnimation(void *);
extern "C" void PickRandomMessageFromBank55(s32);
extern "C" void InitializeNameKeyboardLayout(void *, s32, s32, s32, s32);
extern "C" void ReleaseWidgetBuffers(void *);
extern "C" void OpenTextInputEditor(void *, void *);
extern "C" void WriteEditedText_0203b55c(void *, u8 *, s32);
extern "C" void OpenTextEditorField(void *, s32);
extern "C" void CallLoadCanvasTextScreen(void *);
extern "C" void SetBackgroundControlValue(void *, s32);
extern "C" void SetMenuMessageTextExpanded(void *, s32);
extern "C" void ReleaseSceneResources_021df3d4(void *);
extern "C" void SetProfileControlsVisibility(void *);
extern "C" void ActivateSceneTextEditor(void *);
extern "C" void DrawThreeSpriteLabels(void *, M2C_UNK *);


struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void UpdateProfileSceneMic(void *arg0) {
    if (((u32) (M2C_FIELD(&target_021a2b3c, u8 *, 5) << 0x1E) >> 0x1F) != 0) {
        M2C_FIELD(arg0, s32 *, 0x11BEC) = 0;
    }
    M2C_FIELD(arg0, s32 *, 0x11BEC) = (s32) (M2C_FIELD(arg0, s32 *, 0x11BEC) + 1);
    UpdateMenuTextScroll(((u8 *)arg0) + 0x23E8);
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
    UpdateMicPitchLevel(((u8 *)arg0) + 0x10B88);
}