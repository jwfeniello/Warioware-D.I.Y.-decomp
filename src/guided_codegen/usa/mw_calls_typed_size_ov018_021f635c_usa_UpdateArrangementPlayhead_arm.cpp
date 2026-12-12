/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateArrangementPlayhead ov018_021f635c_usa_UpdateArrangementPlayhead
#define IsArrangementMode5 target_021f7928
#define UpdateArrangementPreviewPlayback target_021f3d84
#define GetArrangementBarX target_021f44b0
#define IsArrangementMode1 target_021f7940
#define UpdateScrollingArrangementScore target_021f4e44
#define UpdateScrollingScoreNotes target_021f574c
#define UpdateSoundPatternMarker target_021f39e0
#define UpdatePlaybackTimeDigits target_021f374c
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define IsArrangementBarEditable target_021f7a8c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define GetTouchPosition target_020059b4
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementModeAtMost2 target_021f79a0
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define InitTempoTiming target_020346e8
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
struct W {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern const short target_0220b5de[];
extern const u8 target_0220b5dc[];
extern u8 *target_021a2c1c;
extern int target_021a2c24;
void HideEditorPanelWithMotion(u8 *), PlaySoundEffectAlt(void *, int),
    PlaySoundEffect(void *, int), SetSoundEditorMode(u8 *, int),
    SelectArrangementSlot(u8 *, int, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, unsigned short, int);
int IsArrangementMode5(u8 *), IsArrangementBarEditable(u8 *, int);
short GetArrangementBarX(u8 *, int), GetAbsoluteX(void *),
    GetAbsoluteY(void *);
}
#define I(o) (*(int *)(s + (o)))
#define src I(0x1c608)
#define dst I(0x1c60c)
#define WIDGET(i) (&((W *)(s + 0xe66c))[(i) + 25])
#define CB(base, o) (*(MemberCallbackRecord *)((base) + (o)))
extern "C" {
extern u8 target_020c97d8[];
unsigned short *GetTouchPosition(void *);
int IsSoundOptionFlag5Clear(u8 *), IsArrangementMode1(u8 *), IsArrangementModeAtMost2(u8 *);
void SetPromptTextImmediate(u8 *, int), SetSpriteAnimationIndex(void *, int);
}
extern "C" {
extern u8 target_021a2b75;
extern int target_021a2c0c;
void SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int),
    InitTempoTiming(void *, int);
}
#define S(o) (*(short *)(s + (o)))
extern "C" {
extern u8 target_021a2b6b, target_021a2b75;
void UpdateArrangementPreviewPlayback(u8 *), target_021f5298(u8 *), UpdateScrollingArrangementScore(u8 *),
    UpdateScrollingScoreNotes(u8 *), UpdateSoundPatternMarker(u8 *), UpdatePlaybackTimeDigits(u8 *);
}
struct Visible {
  unsigned char pad : 3, shown : 1, hi : 4;
};

extern "C" void UpdateArrangementPlayhead(u8 *s) {
  int x;
  short y;
  int t;
  int sync = 1;
  if (I(0x1c600) != I(0x1c5f8))
    sync = 0;
  if (IsArrangementMode5(s)) {
    if ((target_021a2b6b || target_021a2b75 || s[0x1c9e4]) && sync &&
        ((Visible *)(s + 0xdd14))->shown)
      UpdateArrangementPreviewPlayback(s);
  } else if (IsArrangementMode1(s))
    UpdateArrangementPreviewPlayback(s);
  if (sync) {
    I(0x1c600) = I(0x1c5f8);
    if (IsArrangementMode5(s))
      target_021f5298(s);
    else
      UpdateScrollingArrangementScore(s);
  } else {
    int diff = I(0x1c5f8) - I(0x1c600), step = diff / 4;
    if (diff > 0) {
      if (step < 0x8000)
        step = 0x8000;
      I(0x1c600) += step;
      if (I(0x1c600) > I(0x1c5f8))
        I(0x1c600) = I(0x1c5f8);
    } else {
      if (step > -0x8000)
        step = -0x8000;
      I(0x1c600) += step;
      if (I(0x1c600) < I(0x1c5f8))
        I(0x1c600) = I(0x1c5f8);
    }
    UpdateScrollingScoreNotes(s);
  }
  t = I(0x1c5f8);
  UpdateSoundPatternMarker(s);
  x = 9;
  y = GetArrangementBarX(s, 0);
  if (t >= 0xb40000) {
    if (IsArrangementMode5(s))
      y += 56;
    else
      y += 48;
  }
  x += (t % 0xb40000 / 4) * 240 / 0x2d0000;
  S(0x12e60) = x;
  S(0x12e62) = y;
  UpdatePlaybackTimeDigits(s);
}
