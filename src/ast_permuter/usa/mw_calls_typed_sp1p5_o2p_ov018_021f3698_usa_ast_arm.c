/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTempoIndexDigits ov018_021f3698_usa_ast
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define IsArrangementModeAtMost2 target_021f79a0
#define GetCurrentSoundSelectionByte target_021f78a0
#define GetArrangementBarX target_021f44b0
#define DrawGlyphToImageBuffer target_02039a64
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define GetCurrentSoundSelectionValue target_021f78e4
#define IsArrangementMode5 target_021f7928
#define IsSoundOptionFlag4Clear target_021f79c0
#define IsArrangementBarEditable target_021f7a8c
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define MemCopyAsm target_020956d8
#define RefreshArrangementBarImages target_021f3560
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define SetArrangementStripSpritePosition target_021f4464
#define UpdateSoundPatternHighlights target_021f4510
#define BuildSoundPatternBeatMasks target_021f6f18
#define SelectSoundPanelLayout target_021f75bc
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
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021fef78;
extern M2C_UNK target_021fef80;
extern M2C_UNK target_0220b5dc;
extern M2C_UNK target_0220b5de;
extern s32 target_021a2bf4;
extern s32 target_021a2bfc;
extern s32 target_021a2c24;
extern u64 target_020b3f68_pair();
extern u8 *target_021a2c1c;
s16 GetArrangementBarX(void *);
s32 DrawGlyphToImageBuffer(void *, void *, s32, s32);
s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 IsSoundPatternInactive_021ed3c8(u8 *, s32);
s32 GetCurrentSoundSelectionValue(void *);
s32 IsArrangementMode5(void *);
s32 IsArrangementModeAtMost2(void *);
s32 IsSoundOptionFlag4Clear(void);
s32 IsArrangementBarEditable(void *, s32);
u8 GetCurrentSoundSelectionByte(void *);
void SetSpriteAnimationIndex(void *, s16);
void UpdateAnimationTimer(void *);
void SetWidgetPosition(void *, s16, s16);
void SetControlVisibility(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);
void NNS_SndPlayerSetVolume(void **, s8);
void SndPlayerSetTrackPan(void **, s32, s8);
void NNS_SndPlayerSetTempoRatio(void **, u16);
void MemCopyAsm(void *, u32, u32);
void RefreshArrangementBarImages(void *);
void target_021f3698(void *);
void UpdatePlaybackTimeDigits(void *);
void UpdateSongLengthTimeDigits(void *);
void SetArrangementStripSpritePosition(void *, s32, s16, s16);
void UpdateSoundPatternHighlights(void *);
void BuildSoundPatternBeatMasks(void *);
void SelectSoundPanelLayout(void *, s32);


void UpdateTempoIndexDigits(void *arg0)
{
  s32 temp_r4;
  void *temp_r0;
  if (IsArrangementModeAtMost2(arg0) != 0)
  {
    return;
  }
  temp_r4 = GetCurrentSoundSelectionByte(arg0) + 6;
  temp_r0 = arg0;
  temp_r0 = temp_r0 + 0xB284;
  if (temp_r4 < 0xA)
  {
    SetControlVisibility(temp_r0, 0);
    SetSpriteAnimationIndex(arg0 + 0xB4BC, (s16) (temp_r4 + 0x185));
    return;
  }
  SetControlVisibility(temp_r0, 1);
  SetSpriteAnimationIndex(arg0 + 0xB34C, (s16) (_s32_div_f(temp_r4, 0xA) + 0x185));
  SetSpriteAnimationIndex(arg0 + 0xB4BC, (s16) (((u32) (((u64) target_020b3f68_pair(temp_r4, 0xA)) >> 32)) + 0x185));
}



