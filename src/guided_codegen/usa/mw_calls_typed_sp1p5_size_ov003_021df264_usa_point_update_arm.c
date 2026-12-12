/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021df264 ov003_021df264_usa_point_update
#define LoadSceneTilesWithAnimation target_021dfa00
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define InitSceneWithArgs_021dfdac target_021dfdac
#define ScrollPanelUp target_021e007c
#define GetDateTimeFields target_0200131c
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CheckFileExistsWhenIdle target_0200604c
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadCharacterGraphicsFile target_020088e0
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
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetEntryAnimation target_02011960
#define CommitSaveWithWorkerSync target_0202c25c
#define GetLatestDate target_0202d3c4
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define InitSceneFadeAnimation target_02039948
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define SetMenuMessageTextExpanded target_02043ae4
#define HideControlAndRefresh target_02045e50
#define RuntimeU32Div target_020b4174
#define ShutdownCalendarScene target_021def6c
#define InitCalendarCursorPosition target_021defdc
#define DrawCalendarMessages target_021df3c0
#define Thunk_DestructSceneDeleting_ov010_021e0040 target_021e0040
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
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK LoadSceneTilesWithAnimation;
extern M2C_UNK target_021dfdaa;
extern M2C_UNK InitSceneWithArgs_021dfdac;
extern M2C_UNK target_021dffe8;
extern M2C_UNK target_021dfff4;
extern M2C_UNK target_021e0004;
extern M2C_UNK target_021e0010;
extern M2C_UNK target_021e0020;
extern M2C_UNK ScrollPanelUp;
extern M2C_UNK target_021e0088;
extern s32 GetDateTimeFields();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 PlaySoundEffect();
extern s32 StartScreenFadeOnce();
extern s32 ResetMenuSoundState();
extern s32 CheckFileExistsWhenIdle();
extern s32 LoadSceneResourceDefault();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LoadCharacterGraphicsFile();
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
extern s32 SetControlVisibility();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 CommitSaveWithWorkerSync();
extern s32 GetLatestDate();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 InitSceneFadeAnimation();
extern s32 CallLoadCanvasTextScreen();
extern s32 SetBackgroundControlValue();
extern s32 SetMenuMessageTextExpanded();
extern s32 HideControlAndRefresh();
extern s32 RuntimeU32Div();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2cbc;
extern s32 target_021a5850;
extern s32 ShutdownCalendarScene();
extern s32 InitCalendarCursorPosition();
extern s32 DrawCalendarMessages();
extern s32 target_021df570;
extern s32 target_021dfda8;
extern s32 target_021e0030;
extern s32 Thunk_DestructSceneDeleting_ov010_021e0040;
extern s32 target_021e0050;
extern s32 target_021e0068;
extern u64 target_020b4174_pair();

void StartFadeAndSetCursor_021df264(void *arg0, s32 arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x4798), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&LoadSceneTilesWithAnimation, s32 *, 8);
        point.y = VOL_FIELD(&LoadSceneTilesWithAnimation, s32 *, 0xC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x484C)) = point;
    }
}
