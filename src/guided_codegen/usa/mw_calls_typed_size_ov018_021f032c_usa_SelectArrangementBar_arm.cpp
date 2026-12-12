/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementBar ov018_021f032c_usa_SelectArrangementBar
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SelectArrangementSlot target_021f6df4
#define IsArrangementMode5 target_021f7928
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define SetSoundEditorMode target_021f66a4
#define GetTouchPosition target_020059b4
#define IsArrangementMode1 target_021f7940
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define SelectSoundPattern target_021f6550
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define IsArrangementBarEditable target_021f7a8c
#define GetArrangementBarX target_021f44b0
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetPromptTextImmediate target_02039814
#define InitTempoTiming target_020346e8
#define HasActiveSoundPattern target_021f7958
#define DoNothing_021f5ba0 target_021f5ba0
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define RefreshArrangementBarControls_021f3af0 target_021f3af0
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementModeAtMost2 target_021f79a0
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
struct W {
  u8 data[368];
};
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern short target_0220b5de[];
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
extern int target_021a2bf4, target_021a2bfc;
int IsSoundPatternInactive_021ed3c8(u8 *, int), HasActiveSoundPattern(u8 *);
void SelectSoundPattern(u8 *, int), DoNothing_021f5ba0(u8 *, int),
    UpdateAnimationTimer(void *), SetWidgetPosition(void *, short, short),
    RefreshArrangementBarControls_021f3af0(u8 *);
}

extern "C" void SelectArrangementBar(u8 *s, u8 *w) {
  if (IsArrangementMode1(s) && !IsArrangementMode5(s)) {
    int i = w[188] - 25;
    if (i < target_021a2c1c[2]) {
      SelectArrangementSlot(s, i, 0);
      target_021a2bfc = i;
      InitTempoTiming(s + 0x1c5e4, i << 5);
    }
    return;
  }
  if (IsArrangementMode5(s)) {
    int i = w[188] - 25;
    if (i != target_021a2bf4) {
      SetEntryAnimation(&((W *)(s + 0xe66c))[target_021a2bf4], 0, 0);
      target_021a2bf4 = i;
      SetEntryAnimation(&((W *)(s + 0xe66c))[i], 0, 1);
      short x = target_0220b5de[(target_021a2bf4 + 25) * 32];
      short y = GetArrangementBarX(s, target_021a2bf4);
      MoveWidgetToAbsolutePositionAlt(s + 0x12cdc, x, y, 8, 4);
      SelectSoundPattern(s, target_021a2bf4);
      PlaySoundEffect(s + 0x25a0, 14);
    }
    return;
  }
  int i = w[188] - 25;
  dst = i;
  if (I(0x1c5cc) == 2 && IsSoundPatternInactive_021ed3c8(target_021a2c1c, i))
    return;
  SelectSoundPattern(s, i);
  if (I(0x1c5cc) == 2) {
    if (i != target_021a2bfc)
      PlaySoundEffect(s + 0x25a0, 14);
    SelectArrangementSlot(s, i, 0);
    DoNothing_021f5ba0(s, i);
    return;
  }
  if (IsSoundPatternInactive_021ed3c8(target_021a2c1c, i)) {
    SetControlVisibility(s + 0xb844, 1);
    SetControlVisibility(s + 0xbd6c, 0);
    if (HasActiveSoundPattern(s))
      SetControlVisibility(s + 0xb91c, 1);
    else
      SetControlVisibility(s + 0xb91c, 0);
  } else {
    SetControlVisibility(s + 0xb844, 0);
    SetControlVisibility(s + 0xbd6c, 1);
  }
  if (!IsArrangementBarEditable(s, i) || !s[0x22455]) {
    if (i != target_021a2bfc)
      PlaySoundEffect(s + 0x25a0, 14);
    SetSoundEditorMode(s, 0);
    if (!s[0x22455]) {
      if (IsSoundPatternInactive_021ed3c8(target_021a2c1c, i)) {
        SetControlVisibility(s + 0xb844, 1);
        SetControlVisibility(s + 0xbd6c, 0);
      } else {
        SetControlVisibility(s + 0xb844, 0);
        SetControlVisibility(s + 0xbd6c, 1);
      }
    }
  } else {
    PlaySoundEffect(s + 0x25a0, 14);
    int tx = GetTouchPosition(target_020c97d8)[0],
        ty = GetTouchPosition(target_020c97d8)[1];
    short x = GetAbsoluteX(w), y = GetAbsoluteY(w);
    I(0x1c618) = tx - x;
    I(0x1c61c) = ty - y;
    src = i;
    SetSoundEditorMode(s, 3);
    UpdateAnimationTimer(s + 0x12fe0);
    S(0x12fd0) = x + 10;
    S(0x12fd2) = y;
    SetWidgetPosition(s + 0x12fbc, 0, 0);
    MemberCallbackRecord a = target_0220a244[55];
    a.encodedThisAdjustment -= 112;
    CB(w, 0x74) = a;
    MemberCallbackRecord b = target_0220a244[54];
    b.encodedThisAdjustment -= 112;
    CB(w, 0x5c) = b;
    s[0x22456] = 1;
    PlaySoundEffect(s + 0x25a0, 50);
    I(0x2244c) = 0;
    I(0x22450) = 0;
    s[0x22454] = 0;
    s[0x12f2a] = 2;
    s[0xa9ea] = 1;
    s[0xab5a] = 1;
    s[0xcbba] = 1;
    s[0xcd2a] = 1;
    SetPromptTextImmediate(s, GetMessageString(target_021a2760, 0x170003));
  }
  if (i == target_021a2bfc) {
    if (!IsArrangementMode1(s) && !IsArrangementMode5(s)) {
      SetSpriteAnimationIndex(s + 0xdadc, 142);
      SetSpriteAnimationIndex(s + 0xdc4c, 145);
      s[0xda40] |= 4;
      s[0xdbb0] |= 4;
    }
  } else {
    SelectArrangementSlot(s, i, 0);
    RefreshArrangementBarControls_021f3af0(s);
  }
}
