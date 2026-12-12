/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedTextAndShowPromptState ov006_021e0334_usa_point_update
#define WriteEditedText_0203b55c target_0203b55c
#define ShowControlWithParams target_02012198
#define DrawThreeSpriteLabels target_021e1110
#define ShowRecordScenePrompt_021e209c target_021e209c
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define RequestSceneMode target_02002298
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CheckFileExistsWhenIdle target_0200604c
#define SetSoundModeBySetting target_020060b8
#define SetMasterVolume target_0200620c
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
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SaveWidgetPositionAndReset target_0200ee98
#define RestartControlAnimation target_0200f274
#define SetControlOffsetY target_0200f53c
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define CallResetPitchDetector target_02017b9c
#define InitMicSampler target_02018318
#define OpenFileOrPanic target_02018384
#define StartSoundStreamIfInactive target_020183a4
#define StopSoundStreamIfActive target_020183dc
#define ResetSaveDataAndMarkDirty target_0202876c
#define UpdateSaveDayAndMacCheck target_0202b1b0
#define CommitSaveWithWorkerSync target_0202c25c
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define SetSelectionPromptLayout target_02038880
#define SizePromptToText target_020388fc
#define InitSceneFadeAnimation target_02039948
#define GetScenePromptConfig target_0203a2dc
#define InitializeNameKeyboardLayout target_0203ac8c
#define ReleaseWidgetBuffers target_0203b2e8
#define OpenTextEditorField target_0203cd4c
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define SetMenuMessageTextExpanded target_02043ae4
#define GetArrayElement16 target_02088374
#define ReleaseSceneResources_021df3d4 target_021df3d4
#define SetupPrompt_021e053c target_021e053c
#define SetProfileControlsVisibility target_021e0dd8
#define SelectProfileMenuItem target_021e0e64
#define ShowProfileSettingsEntry target_021e0f88
#define StartAnimationAndSetFrame_021e136c target_021e136c
#define GetRuleFrameEntry target_021e1a2c
#define PickRandomSceneVariant_021e20ac target_021e20ac
#define ConfigureMenuDisplayMode target_021e20bc
#define Thunk_DestructMusicArrangeScene_021e212c target_021e212c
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
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e17a0;
extern M2C_UNK target_021e2064;
extern M2C_UNK target_021e2074;
extern M2C_UNK target_021e2080;
extern M2C_UNK target_021e208c;
extern M2C_UNK ShowRecordScenePrompt_021e209c;
extern M2C_UNK target_021e20cc;
extern M2C_UNK target_021e20d8;
extern M2C_UNK target_021e20e4;
extern M2C_UNK target_021e20f0;
extern s32 ReleaseImageBuffer();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 LoadTwoResources();
extern s32 RequestSceneMode();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 PlaySoundEffect();
extern s32 StartScreenFadeOnce();
extern s32 ResetMenuSoundState();
extern s32 CheckFileExistsWhenIdle();
extern s32 SetSoundModeBySetting();
extern s32 SetMasterVolume();
extern s32 LoadBackgroundDefault();
extern s32 LoadCharacterGraphicsFile();
extern s32 AllocateTileBuffer();
extern s32 ReleaseTileBuffer();
extern s32 FillTilemapRange();
extern s32 LoadScreenTilemap();
extern s32 ResetBackgroundLayers();
extern s32 ReloadBackgroundPalettes();
extern s32 SetSpriteAnimationIndex();
extern s32 LoadSceneCharResource();
extern s32 LoadAndRegisterPaletteFile();
extern s32 LoadAndRegisterTextureFile();
extern s32 LoadMessageBank();
extern s32 FreeResourceSlot();
extern s32 GetMessageString();
extern s32 StartWidgetMotionDefault();
extern s32 UpdateAnimationTimer();
extern s32 SeekControlAnimationToEnd();
extern s32 SetControlVisibility();
extern s32 SaveWidgetPositionAndReset();
extern s32 RestartControlAnimation();
extern s32 SetControlOffsetY();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetSpriteAnimParams();
extern s32 ShowControlWithParams();
extern s32 CallResetPitchDetector();
extern s32 InitMicSampler();
extern s32 OpenFileOrPanic();
extern s32 StartSoundStreamIfInactive();
extern s32 StopSoundStreamIfActive();
extern s32 ResetSaveDataAndMarkDirty();
extern s32 UpdateSaveDayAndMacCheck();
extern s32 CommitSaveWithWorkerSync();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 ConfigurePromptWindow_020386ec();
extern s32 HideTransferPromptControls();
extern s32 SetSelectionPromptLayout();
extern s32 SizePromptToText();
extern s32 InitSceneFadeAnimation();
extern s32 GetScenePromptConfig();
extern s32 InitializeNameKeyboardLayout();
extern s32 ReleaseWidgetBuffers();
extern s32 WriteEditedText_0203b55c();
extern s32 OpenTextEditorField();
extern s32 CallLoadCanvasTextScreen();
extern s32 SetBackgroundControlValue();
extern s32 SetMenuMessageTextExpanded();
extern s32 GetArrayElement16();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a5850;
extern s32 ReleaseSceneResources_021df3d4();
extern s32 target_021e044c();
extern s32 SetupPrompt_021e053c();
extern s32 SetProfileControlsVisibility();
extern s32 SelectProfileMenuItem();
extern s32 ShowProfileSettingsEntry();
extern s32 DrawThreeSpriteLabels();
extern s32 StartAnimationAndSetFrame_021e136c;
extern s32 target_021e13ac;
extern s32 target_021e146c;
extern s32 GetRuleFrameEntry;
extern s32 target_021e1aec;
extern s32 target_021e1da4;
extern s32 target_021e1ea4;
extern s32 PickRandomSceneVariant_021e20ac;
extern s32 ConfigureMenuDisplayMode;
extern s32 target_021e2104;
extern s32 target_021e2118;
extern s32 Thunk_DestructMusicArrangeScene_021e212c;
extern s32 target_021e2158;
extern s32 target_021e216c;
extern s32 target_021e217c;
extern s32 target_021e218c;
extern u8 target_021a2d4c;
extern u8 target_021a2d5f;

void WriteEditedTextAndShowPromptState(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r0;
    s32 temp_r1;

    temp_r0 = VOL_FIELD(arg0, s32 *, 0x11BE4);
    switch (temp_r0) {
    case 0:
        WriteEditedText_0203b55c(arg0 + 0x5514, arg0 + 0x10B60, 0);
        break;
    case 1:
        WriteEditedText_0203b55c(arg0 + 0x5514, arg0 + 0x10B73, 0);
        DrawThreeSpriteLabels((s32) arg0, (s32) (arg0 + 0x10B73));
        break;
    }
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x5438), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e17a0, s32 *, 0xE8);
        point.y = VOL_FIELD(&target_021e17a0, s32 *, 0xEC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x54EC)) = point;
    }
}
