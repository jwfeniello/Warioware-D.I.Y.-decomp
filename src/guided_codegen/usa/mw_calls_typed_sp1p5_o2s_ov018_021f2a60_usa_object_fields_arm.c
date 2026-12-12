/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundSlotPromptOption ov018_021f2a60_usa_object_fields
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AnimatePromptTextFromTable target_02037cf8
#define SetSoundSlotParameter target_021f4ca0
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define GetArrangementBarX target_021f44b0
#define DynamicCast target_020b6384
#define HasActiveSoundPattern target_021f7958
#define GetMessageString target_0200c3cc
#define GetTouchPosition target_020059b4
#define SetAnimationIfChanged target_0200aa6c
#define EnableButtonAndRefresh target_0200e47c
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define RestartControlAnimation target_0200f274
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define SetPromptTextImmediate target_02039814
#define HideElementAtD4C target_0203984c
#define PositionSoundPatternCursor target_021f3460
#define RefreshArrangementBarImages target_021f3560
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define SetArrangementStripSpritePosition target_021f4464
#define UpdateSoundPatternHighlights target_021f4510
#define SaveSongUndoSnapshot target_021f4584
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define SetSoundSlotSelection target_021f4ce0
#define DoNothing_021f5ba0 target_021f5ba0
#define SelectSoundPattern target_021f6550
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define BuildSoundPatternBeatMasks target_021f6f18
#define CopySoundPattern target_021f719c
#define MoveSongRecord target_021f7238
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
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_0220a244;
extern M2C_UNK target_0220ad1c;
extern M2C_UNK target_0220b5dc;
extern M2C_UNK target_0220b5de;
extern s32 *target_021a2c1c;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern s32 target_021a2c0c;
extern u32 target_021a2bfc;
extern u8 target_021a2b75;
s16 GetAbsoluteX(void *);
s16 GetAbsoluteY(void *);
s16 GetArrangementBarX(void *);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 HasActiveSoundPattern(void *);
s8 * GetMessageString(M2C_UNK *, s32);
u16 * GetTouchPosition(void *);
void PlaySoundEffect(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetAnimationIfChanged(void *, s32);
void EnableButtonAndRefresh(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void RestartControlAnimation(void *, u16);
void SetControlOffsetYAndRefresh(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void InitTempoTiming(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void ConfigurePromptActions_02038290(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void SizePromptToText(void *, void *, s32, s32, u8, s16, s16, s32);
void SetPromptTextImmediate(void *, s32);
void HideElementAtD4C(void *);
void PositionSoundPatternCursor(void *, s32);
void RefreshArrangementBarImages(void *);
void UpdatePlaybackTimeDigits(void *);
void UpdateSongLengthTimeDigits(void *);
void SetArrangementStripSpritePosition(void *, s32, s16, s16);
void UpdateSoundPatternHighlights(void *);
void SaveSongUndoSnapshot(void *);
void SaveSongUndoSnapshotFromSource(void *);
void SetSoundSlotParameter(s32, u8, u8);
void SetSoundSlotSelection(s32, s8);
void DoNothing_021f5ba0(void);
void SelectSoundPattern(void *, u32);
void SetSoundEditorMode(void *, u32);
void SelectArrangementSlot(void *, u32, s32);
void BuildSoundPatternBeatMasks(void *);
void CopySoundPattern(void *, M2C_UNK *);
void MoveSongRecord(void *, s32, s32);

void SelectSoundSlotPromptOption(void *arg0, void *arg1) {
    s32 temp_r0;
    u8 temp_r6;

    temp_r6 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (M2C_FIELD(arg0, s32 *, 0x209F8) != temp_r6) {
        AnimatePromptTextFromTable(arg0, arg1, 0, 0);
        M2C_FIELD(arg0, s32 *, 0x209F8) = (s32) temp_r6;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x1ABDC, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, 4U);
        SetSpriteAnimationIndex(arg0 + 0x1AE14, (s16) (M2C_FIELD(arg0, s32 *, 0x209F8) + 0x6A));
        temp_r0 = M2C_FIELD(arg0, s32 *, 0x209F8);
        if (temp_r0 != 0) {
            SetSpriteAnimationIndex(arg0 + 0x1AF84, (s16) (temp_r0 + 0x6E));
            SetControlVisibility(arg0 + 0x1AEBC, 1);
        } else {
            SetControlVisibility(arg0 + 0x1AEBC, 0);
        }
{u8 *base=(u8*)arg0 + 0x20000;u32 x=*(s32 *)(base+(2540));u32 y=*(s32 *)(base+(2552));SetSoundSlotParameter((s32)arg0,x,y);}
        PlaySoundEffect(arg0 + 0x25A0, 0xE);
    }
}
