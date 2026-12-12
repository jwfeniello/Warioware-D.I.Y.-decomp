/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenArrangementBarMenu ov018_021ef6a8_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define IsArrangementBarEditable target_021f7a8c
#define ReleaseImageBuffer target_01ff8364
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define ReleaseTileBuffer target_02008dec
#define SetSpriteAnimationIndex target_0200aa2c
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
#define SeekKeyframeToEnd target_0200d3d8
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define DestroySceneWidgetResources target_02035ad4
#define AnimatePromptTextFromTable target_02037cf8
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define ConfigurePromptPositions_02038a28 target_02038a28
#define DrawEditorPromptBackground target_02038ca0
#define SetPromptTextImmediate target_02039814
#define HideEditorPanelWithMotion target_02039864
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define InitSongArrangementScene target_021ed9a0
#define SetupSoundPanel target_021f33b0
#define UpdateTempoIndexDigits target_021f3698
#define UpdateSongLengthTimeDigits target_021f38f0
#define HideBgLayers_021f43fc target_021f43fc
#define SetBgLayersVisibility_021f4430 target_021f4430
#define GetArrangementBarX target_021f44b0
#define InitScorePlaybackView target_021f5fec
#define SelectSoundPattern target_021f6550
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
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
extern M2C_UNK *target_021a2c08;
extern M2C_UNK *target_021a2c20;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220a244;
extern M2C_UNK target_0220b5de;
extern s32 ReleaseImageBuffer();
extern s32 FreeHeapLocked();
extern s32 PlaySoundEffect();
extern s32 ReleaseTileBuffer();
extern s32 SetSpriteAnimationIndex();
extern s32 FreeResourceSlot();
extern s32 GetMessageString();
extern s32 SeekKeyframeToEnd();
extern s32 SetControlVisibility();
extern s32 RestartControlAnimation();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 InitTempoTiming();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 AnimatePromptTextFromTable();
extern s32 ConfigurePromptActions_02038290();
extern s32 SizePromptToText();
extern s32 ConfigurePromptPositions_02038a28();
extern s32 DrawEditorPromptBackground();
extern s32 SetPromptTextImmediate();
extern s32 HideEditorPanelWithMotion();
extern s32 target_021a2760;
extern s32 target_021a2bf4;
extern s32 target_021a2bfc;
extern s32 target_021a2c0c;
extern s32 target_021a2c24;
extern s32 target_021a2c48;
extern s32 IsSoundPatternInactive_021ed3c8();
extern s32 InitSongArrangementScene();
extern s32 SetupSoundPanel();
extern s32 UpdateTempoIndexDigits();
extern s32 UpdateSongLengthTimeDigits();
extern s32 HideBgLayers_021f43fc();
extern s32 SetBgLayersVisibility_021f4430();
extern s32 GetArrangementBarX();
extern s32 InitScorePlaybackView();
extern s32 SelectSoundPattern();
extern s32 SetSoundEditorMode();
extern s32 SelectArrangementSlot();
extern s32 IsArrangementBarEditable();
extern u8 *target_021a2bf8;
extern u8 *target_021a2c1c;
extern u8 target_021a2b60;
extern u8 target_021a2b6a;
extern u8 target_021a2b6b;
extern u8 target_021a2b75;
extern u8 target_021a5e24;

void OpenArrangementBarMenu(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;
    s32 var_r3;

    if (IsArrangementBarEditable((s32) arg0, target_021a2bfc) != 0) {
        var_r3 = 1;
    } else {
        var_r3 = 3;
    }
    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, var_r3, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x1BC84), 2, 0x10, 8, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_0220a244, s32 *, 0x1F8);
        point.y = VOL_FIELD(&target_0220a244, s32 *, 0x1FC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BD38)) = point;
    }
}
