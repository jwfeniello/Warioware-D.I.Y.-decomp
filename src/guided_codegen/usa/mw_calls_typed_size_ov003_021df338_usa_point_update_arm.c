/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndResetCursor_Ov003 ov003_021df338_usa_point_update
#define LoadSceneTilesWithAnimation target_021dfa00
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define InitSceneWithArgs_021dfdac target_021dfdac
#define Thunk_DestructSceneDeleting_ov010_021e0040 target_021e0040
#define ScrollPanelUp target_021e007c
#define CheckFileExistsWhenIdle target_0200604c
#define GetSpriteShapeSizeIndex target_02007eb0
#define RuntimeU32Div target_020b4174
#define GetMessageString target_0200c3cc_a6
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define GetLatestDate target_0202d3c4
#define UpdateMenuTextScroll target_020437b0
#define ApplyDisplaySettings target_02003e9c_a3
#define PlaySoundEffect target_02005ba4_a4
#define SetControlVisibility target_0200ea20_a3
#define AttachChildToVector_02010eb0 target_02010eb0_a4
#define SetEntryAnimation target_02011960_a4
#define InitSceneFadeAnimation target_02039948_a3
#define CallLoadCanvasTextScreen target_02043688_a3
#define SetMenuMessageTextExpanded target_02043ae4_a3
#define ShutdownCalendarScene target_021def6c_a3
#define InitCalendarCursorPosition target_021defdc_a4
#define DestructCalendarScene target_021de5d8
#define DestroyCalendarScene target_021de694
#define GetDateTimeFields target_0200131c
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define StartScreenFadeOnce target_02005f30
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AttachSpriteWidgetToVector target_020114b0
#define CommitSaveWithWorkerSync target_0202c25c
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define SetBackgroundControlValue target_02043aa0
#define HideControlAndRefresh target_02045e50
#define SetMenuControlsVisibility target_020463c0
#define DrawCalendarMessages target_021df3c0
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
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK LoadSceneTilesWithAnimation;
extern M2C_UNK target_021dfdaa;
extern M2C_UNK InitSceneWithArgs_021dfdac;
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2cbc;
extern s32 target_021a2d24;
extern s32 target_021a5850;
extern s32 target_021df570;
extern s32 target_021dfda8;
extern s32 target_021dffe8;
extern s32 target_021dfff4;
extern s32 target_021e0004;
extern s32 target_021e0010;
extern s32 target_021e0020;
extern s32 target_021e0030;
extern s32 Thunk_DestructSceneDeleting_ov010_021e0040;
extern s32 target_021e0050;
extern s32 target_021e0068;
extern s32 ScrollPanelUp;
extern s32 target_021e0088;
extern u64 target_020b4174_pair();
s32 CheckFileExistsWhenIdle(void *, s32);
s32 GetSpriteShapeSizeIndex(s32);
s32 RuntimeU32Div(s32, s32);
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32, s32, s32);
u32 * LoadAndRegisterPaletteFile(void *, M2C_UNK *, s32);
u32 * LoadAndRegisterTextureFile(void *, M2C_UNK *, s32);
u32 GetLatestDate(void);
u8 UpdateMenuTextScroll(void *);
void  ApplyDisplaySettings(s32, s32, s32);
void  PlaySoundEffect(void *, s32, s32, s32);
void  SetControlVisibility(void *, s32, s32);
void  AttachChildToVector_02010eb0(void *, void *, s32, s32);
void  SetEntryAnimation(void *, s32, s32, s32);
void  InitSceneFadeAnimation(void *, s32, s32);
void  CallLoadCanvasTextScreen(void *, s32, s32);
void  SetMenuMessageTextExpanded(void *, s32, s32);
void  ShutdownCalendarScene(void *, s32, s32);
void  InitCalendarCursorPosition(void *, s32, s32, s32);
void * DestructCalendarScene(void *);
void * DestroyCalendarScene(void *);
void GetDateTimeFields(s32, s32 *, s32 *, s32 *, s32 *);
void LoadTwoResources(M2C_UNK *);
void FreeHeapLocked(void);
void DestructSceneBase(void *);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void LoadSceneResourceDefault(s32, M2C_UNK *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void FillTilemapRange(void *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void ResetBackgroundLayers(M2C_UNK *);
void ReloadBackgroundPalettes(M2C_UNK *);
void SetSpriteAnimationIndex(void *, s16);
void LoadSceneCharResource(s32, M2C_UNK *, s32, s32);
void LoadMessageBank(M2C_UNK *, s32);
void FreeResourceSlot(M2C_UNK *, s32);
void target_0200ea20(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void target_02010eb0(void *, void *);
void AttachSpriteWidgetToVector(void *, void *, M2C_UNK *, s32, void *, s32, s32, s32);
void target_02011960(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void CommitSaveWithWorkerSync(M2C_UNK *);
void InitializeScenePromptControls(void *);
void DestroySceneWidgetResources(void);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetBackgroundControlValue(void *, s32);
void HideControlAndRefresh(void *);
void SetMenuControlsVisibility(void *, s8, s16, s16);
void DrawCalendarMessages(void *);

void ActivateButtonAndResetCursor_Ov003(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, (void *) arg1, 0U, 1, outgoing_0);
    ResetMenuSoundState(&target_020ca010, 0x10);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x4798, 2, 0x10, 1, (u8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&LoadSceneTilesWithAnimation, s32 *, 0x18);
        point.y = VOL_FIELD(&LoadSceneTilesWithAnimation, s32 *, 0x1C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x484C)) = point;
    }
}
