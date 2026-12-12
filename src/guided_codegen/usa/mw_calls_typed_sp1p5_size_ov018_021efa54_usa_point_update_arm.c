/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateArrangementPanel ov018_021efa54_usa_point_update
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateSoundPatternHighlights target_021f4510
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define GetMessageString target_0200c3cc
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define CopySoundRecord target_02031e70
#define ClearAndInitTrackData target_02031ebc
#define InitTempoTiming target_020346e8
#define AnimatePromptTextFromTable target_02037cf8
#define ConfigurePromptPositions_0203822c target_0203822c
#define ConfigurePromptActions_02038290 target_02038290
#define SetSelectionPromptLayout target_02038880
#define SizePromptToText target_020388fc
#define SetWidgetValueAndAnimate target_02039324
#define AnimatePromptText target_0203956c
#define SetPromptTextImmediate target_02039814
#define ShowElementAtD4C target_02039834
#define HideElementAtD4C target_0203984c
#define HideEditorPanelWithMotion target_02039864
#define SumAnimFrameDurations target_0204f2b4
#define GetArrayElement16 target_02088374
#define MemCopyAsm target_020956d8
#define DynamicCast target_020b6384
#define ResetInstrumentPickerSprites target_021deb10
#define UploadDrumPreviewTiles target_021def24
#define PositionSoundPatternCursor target_021f3460
#define RefreshArrangementBarImages target_021f3560
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define SetBgLayersVisibility_021f4430 target_021f4430
#define SetArrangementStripSpritePosition target_021f4464
#define GetArrangementBarX target_021f44b0
#define SaveSongUndoSnapshot target_021f4584
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define SetSoundSlotParameter target_021f4ca0
#define SetSoundSlotSelection target_021f4ce0
#define SetSoundPatternColumnValue target_021f4d20
#define DoNothing_021f5ba0 target_021f5ba0
#define SelectSoundPattern target_021f6550
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define BuildSoundPatternBeatMasks target_021f6f18
#define CopySoundPattern target_021f719c
#define MoveSongRecord target_021f7238
#define IsArrangementMode5 target_021f7928
#define HasActiveSoundPattern target_021f7958
#define IsArrangementBarEditable target_021f7a8c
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
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_0220a244;
extern M2C_UNK target_0220ad1c;
extern M2C_UNK target_0220ae9e;
extern M2C_UNK target_0220aea0;
extern M2C_UNK target_0220b09e;
extern M2C_UNK target_0220b0a0;
extern M2C_UNK target_0220b5dc;
extern M2C_UNK target_0220b5de;
extern s32 PlaySoundEffect();
extern s32 PlaySoundEffectAlt();
extern s32 SetSpriteAnimationIndex();
extern s32 SetAnimationIfChanged();
extern s32 GetMessageString();
extern s32 StartWidgetMotion();
extern s32 UpdateAnimationTimer();
extern s32 EnableButtonAndRefresh();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 GetAbsoluteX();
extern s32 GetAbsoluteY();
extern s32 SetControlPositionAndRefresh();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 RestartControlAnimation();
extern s32 SetControlOffsetYAndRefresh();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 CopySoundRecord();
extern s32 ClearAndInitTrackData();
extern s32 InitTempoTiming();
extern s32 ActivateButtonAndPlaySound();
extern s32 AnimatePromptTextFromTable();
extern s32 ConfigurePromptPositions_0203822c();
extern s32 ConfigurePromptActions_02038290();
extern s32 SetSelectionPromptLayout();
extern s32 SizePromptToText();
extern s32 SetWidgetValueAndAnimate();
extern s32 AnimatePromptText();
extern s32 SetPromptTextImmediate();
extern s32 ShowElementAtD4C();
extern s32 HideElementAtD4C();
extern s32 HideEditorPanelWithMotion();
extern s32 SumAnimFrameDurations();
extern s32 GetArrayElement16();
extern s32 MemCopyAsm();
extern s32 DynamicCast();
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2be4;
extern s32 target_021a2bf4;
extern s32 target_021a2c08;
extern s32 target_021a2c1c;
extern s32 target_021a2c20;
extern s32 target_021a2c24;
extern s32 target_021a2c9c;
extern s32 ResetInstrumentPickerSprites();
extern s32 UploadDrumPreviewTiles();
extern s32 PositionSoundPatternCursor();
extern s32 RefreshArrangementBarImages();
extern s32 UpdatePlaybackTimeDigits();
extern s32 UpdateSongLengthTimeDigits();
extern s32 SetBgLayersVisibility_021f4430();
extern s32 SetArrangementStripSpritePosition();
extern s32 GetArrangementBarX();
extern s32 UpdateSoundPatternHighlights();
extern s32 SaveSongUndoSnapshot();
extern s32 SaveSongUndoSnapshotFromSource();
extern s32 SetSoundSlotParameter();
extern s32 SetSoundSlotSelection();
extern s32 SetSoundPatternColumnValue();
extern s32 DoNothing_021f5ba0();
extern s32 SelectSoundPattern();
extern s32 SetSoundEditorMode();
extern s32 SelectArrangementSlot();
extern s32 BuildSoundPatternBeatMasks();
extern s32 CopySoundPattern();
extern s32 MoveSongRecord();
extern s32 IsArrangementMode5();
extern s32 HasActiveSoundPattern();
extern s32 IsArrangementBarEditable();
extern s8 target_021a2b6b;
extern u32 target_021a2bfc;
extern u8 target_021a2b75;
extern void *target_021a2bf8;

void ActivateArrangementPanel(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r2;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    RestartControlAnimation(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_0220a244, s32 *, 0x210);
        point.y = M2C_FIELD(&target_0220a244, s32 *, 0x214) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
    UpdateSoundPatternHighlights(arg0);
}
