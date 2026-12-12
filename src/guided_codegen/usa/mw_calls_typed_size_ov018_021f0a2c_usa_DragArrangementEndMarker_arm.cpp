/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragArrangementEndMarker ov018_021f0a2c_usa_DragArrangementEndMarker
#define GetTouchPosition target_020059b4
#define SelectArrangementSlot target_021f6df4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetArrangementBarX target_021f44b0
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define InitTempoTiming target_020346e8
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetSoundEditorMode target_021f66a4
#define IsArrangementMode5 target_021f7928
#define IsArrangementBarEditable target_021f7a8c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementMode1 target_021f7940
#define IsArrangementModeAtMost2 target_021f79a0
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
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

extern "C" void DragArrangementEndMarker(u8 *s) {
  int x = GetTouchPosition(target_020c97d8)[0] - I(0x1c618);
  int y = GetTouchPosition(target_020c97d8)[1] - I(0x1c61c);
  for (int i = 0; i < target_021a2c1c[6]; ++i) {
    int xx = *(const short *)(target_0220b5dc + i * 64 + 0x642);
    int yy = GetArrangementBarX(s, i) - 8;
    SetEntryAnimation(&((W *)(s + 0xe66c))[i], 0, 0);
    if (x >= xx - 9 && x <= xx + 9 && y >= yy - 18 && y <= yy + 18)
      I(0x1c614) = i + 1;
  }
  SelectArrangementSlot(s, I(0x1c614) - 1, 0);
  S(0xda28) = 32;
  S(0xda2a) = 51;
  S(0xdb98) = 32;
  S(0xdb9a) = 51;
  S(0xdd08) = 31;
  if (target_021a2b75)
    S(0xdd0a) = target_021a2c0c * 20 + 70;
  else if (s[0x1c5d0] && s[0x1c5d2])
    S(0xdd0a) = I(0x209ec) * 20 + 70;
  else
    S(0xdd0a) = 110;
  for (int i = 0; i < 5; ++i)
    SetControlVisibility(&((W *)(s + 0xce94))[i + 11], 0);
  s[0xda40] &= ~4;
  s[0xdbb0] &= ~4;
  InitTempoTiming(s + 0x1c5e4, (I(0x1c614) - 1) << 5);
  MoveWidgetToAbsolutePositionAlt(s + 0x108ec, x, y, 0, 4);
  I(0x2244c) = x;
  I(0x22450) = y;
}
