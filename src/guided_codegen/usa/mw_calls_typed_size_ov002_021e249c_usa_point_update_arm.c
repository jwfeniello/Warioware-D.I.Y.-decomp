/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartMenuControlAnimationA87 ov002_021e249c_usa_point_update
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define Thunk_DestructMicrogameScene_021ed31c target_021ed31c
#define Thunk_DestructMicrogameScene_021ed33c target_021ed33c
#define SetTrackTempoAndShowControl target_021ed61c
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define UpdateUnlockFlags target_02028c98
#define ApplyUnlockRewards target_020296a8
#define IsMenuStateIdle target_02034e88
#define CheckScriptSceneReady target_02046d6c
#define IsMenuCursorSelectable target_021e7700
#define GetRankedMenuRecord target_021eb42c
#define IsMenuRecordValid target_021eb548
#define UpdateDailyRecords target_021ebeec
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SeekControlAnimationToEnd target_0200e360
#define InitCanvasSurface target_01ff82f0
#define LoadTwoResources target_0200136c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define AllocDynamicBuffer target_02007994
#define LoadSceneResourceDefault target_02007a58
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTileBuffer target_02008d08
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePosition target_0200efac
#define SetScrollY target_0200f4f8
#define StartSlideInVertical target_0200f5a4
#define SetWidgetPositionX target_0200f5e0
#define SetWidgetPositionY target_0200f610
#define SetControlOffsetYAndRefresh target_0200f67c
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define DrawTextToBackgroundLayer target_02016fe4
#define InitAndSetField40 target_020176ac
#define ResetTileRowAndPointer target_0202b428
#define CommitSaveWithWorkerSync target_0202c25c
#define SelectScriptAndLoadRecord target_02034c58
#define CallInitializeScenePromptControls target_0203566c
#define InitializeScenePromptControls target_02035678
#define InitSceneFadeAnimation target_02039948
#define InitSceneScriptControls target_02039d9c
#define SetPositionAndUpdate target_0203d88c
#define ConfigureMenuWidget target_02040a8c
#define SetTextControl220 target_02042af0
#define SetTextControl224 target_02042b08
#define SetTextOffsetAndApply target_02042b20
#define SetTextControl22C target_02042b3c
#define SetTextControl230 target_02042b54
#define SetRecordSlotPointer target_02042b6c
#define SetMenuSpriteSlotPointer target_02042b98
#define SetTextControlLayout target_02042bc4
#define SetMenuSlotPointer target_02042bf4
#define SetField2AC target_02042c20
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define HideControlAndRefresh target_02045e50
#define SetMenuControlsVisibility target_020463c0
#define InitSceneScriptSpriteControl target_02046ca8
#define SceneInit_021e0124 target_021e0124
#define SetSpritePosition_021e194c target_021e194c
#define ReleaseSceneResources_021e1964 target_021e1964
#define ShowMenuNotificationAndSetPos target_021e1cac
#define SetMenuDisplayStateAndZoom target_021e66e0
#define LoadMenuScreenBackgrounds target_021e69a8
#define RefreshMenuSlotVisibility target_021e72a0
#define LoadMenuSlotTilemap target_021e74ac
#define SetMenuPanelControlsVisibility target_021e751c
#define ShowSceneSelectionControls target_021e7668
#define SelectFourOptionMenuEntry target_021e7ba8
#define SelectMenuCategory target_021e7d4c
#define ConfigureRecordMenuActions target_021e97e8
#define RefreshMenuEntryAndChildren target_021ea6d4
#define SetMenuEntryAnimationState target_021eb1ec
#define SetMenuMessageTextIfReady target_021eb284
#define StartMenuZoom target_021eb2c8
#define SortMenuEntriesByScore target_021eb5e4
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021cc990;
extern M2C_UNK Thunk_DestructMicrogameScene_021ed31c;
extern M2C_UNK Thunk_DestructMicrogameScene_021ed33c;
extern M2C_UNK target_021ed3f0;
extern M2C_UNK target_021ed484;
extern M2C_UNK target_021ef7c0;
extern s32 target_021a0a38;
extern s32 target_021a0a6c;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2bdc;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c24;
extern s32 target_021a2c60;
extern s32 target_021a2c7c;
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021ed444;
extern s32 target_021ed51c;
extern s32 target_021ed59c;
extern s32 SetTrackTempoAndShowControl;
extern s32 ApplySceneLayerStep_021ed69c;
extern s32 target_021ed75c;
extern s32 target_021edcdc;
extern s32 target_021ee09c;
extern s32 target_021ee49c;
extern s32 target_021f014c;
extern s32 target_021f01cc;
extern s32 target_021f0354;
extern s32 target_021f060c;
extern s32 target_021f070c;
extern s32 target_021f088c;
extern s32 target_021f0dcc;
extern s32 target_021f11cc;
extern s32 target_021f170c;
extern s32 target_021f1d4c;
extern s32 target_021f2414;
extern s32 target_021f2420;
extern s32 target_021f2430;
extern s32 target_021f2440;
extern s32 target_021f2450;
extern s32 target_021f2460;
extern s32 target_021f2474;
extern s32 target_021f2484;
extern s32 target_021f2498;
extern s32 target_021f24a8;
extern s32 target_021f24bc;
extern s32 target_021f24cc;
extern s32 target_021f24dc;
extern s32 target_021f24ec;
extern s32 target_021f24fc;
extern s32 target_021f250c;
extern s32 target_021f2520;
extern s32 target_021f2534;
extern s32 target_021f2540;
extern s32 target_021f2554;
extern u32 target_020c0b64;
extern u8 target_020c0b55;
extern u8 target_021a2b67;
extern u8 target_021a2b68;
s32 LoadCanvasCharFileWithFormat();
s32 CheckFileExistsWhenIdle();
s32 UpdateUnlockFlags();
s32 ApplyUnlockRewards();
s32 IsMenuStateIdle();
s32 CheckScriptSceneReady();
s32 IsMenuCursorSelectable();
s32 GetRankedMenuRecord();
s32 IsMenuRecordValid();
s32 UpdateDailyRecords();
u32 * LoadAndRegisterPaletteFile();
u32 * LoadAndRegisterTextureFile();
u32 SeekControlAnimationToEnd();
void InitCanvasSurface();
void LoadTwoResources();
void DestructSceneBase();
void ApplyDisplaySettings();
void PlaySoundEffect();
void StartScreenFadeOnce();
void AllocDynamicBuffer();
void LoadSceneResourceDefault();
void LoadBackgroundDefault();
void LoadBgPaletteSlot();
void LoadCharacterGraphicsFile();
void AllocateTileBuffer();
void SetSceneLayerParams();
void FillTilemapRange();
void LoadScreenTilemap();
void ResetBackgroundLayers();
void ReloadBackgroundPalettes();
void SetSpriteAnimationIndex();
void LoadSceneCharResource();
void LoadMessageBank();
void StartAnimationSimple();
void UpdateAnimationTimer();
void SetControlVisibility();
void SetAnimationActive();
void MoveWidgetToAbsolutePosition();
void RestartControlAnimation();
void SetScrollY();
void StartSlideInVertical();
void SetWidgetPositionX();
void SetWidgetPositionY();
void SetControlOffsetYAndRefresh();
void AttachChildToVector_02010eb0();
void AttachSpriteWidgetToVector();
void SetSpriteAnimParams();
void SetEntryAnimation();
void ShowControlWithParams();
void DrawTextToBackgroundLayer();
void InitAndSetField40();
void ResetTileRowAndPointer();
void CommitSaveWithWorkerSync();
void SelectScriptAndLoadRecord();
void CallInitializeScenePromptControls();
void InitializeScenePromptControls();
void InitSceneFadeAnimation();
void InitSceneScriptControls();
void SetPositionAndUpdate();
void ConfigureMenuWidget();
void SetTextControl220();
void SetTextControl224();
void SetTextOffsetAndApply();
void SetTextControl22C();
void SetTextControl230();
void SetRecordSlotPointer();
void SetMenuSpriteSlotPointer();
void SetTextControlLayout();
void SetMenuSlotPointer();
void SetField2AC();
void CallLoadCanvasTextScreen();
void SetBackgroundControlValue();
void HideControlAndRefresh();
void SetMenuControlsVisibility();
void InitSceneScriptSpriteControl();
void SceneInit_021e0124();
void SetSpritePosition_021e194c();
void ReleaseSceneResources_021e1964();
void ShowMenuNotificationAndSetPos();
void SetMenuDisplayStateAndZoom();
void LoadMenuScreenBackgrounds();
void RefreshMenuSlotVisibility();
void LoadMenuSlotTilemap();
void SetMenuPanelControlsVisibility();
void ShowSceneSelectionControls();
void SelectFourOptionMenuEntry();
void SelectMenuCategory();
void ConfigureRecordMenuActions();
void RefreshMenuEntryAndChildren();
void SetMenuEntryAnimationState();
void SetMenuMessageTextIfReady();
void StartMenuZoom();
void SortMenuEntriesByScore();

void RestartMenuControlAnimationA87(void *arg0, void *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
    M2C_FIELD(&target_021a4d24, s8 *, 0xA87) = 1;
    SetEntryAnimation(arg0 + 0xB774, 1, 0);
    SetControlVisibility(arg0 + 0xDCD4, 1);
    M2C_FIELD(arg0, s8 *, 0x2DC59) = 1;
    RestartControlAnimation(arg0 + 0x21C9C, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x1B0);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x1B4) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x21D50)) = point;
    }
}
