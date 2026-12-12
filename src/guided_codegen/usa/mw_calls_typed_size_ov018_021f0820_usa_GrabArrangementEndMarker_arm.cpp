/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GrabArrangementEndMarker ov018_021f0820_usa_GrabArrangementEndMarker
#define PlaySoundEffect target_02005ba4
#define GetTouchPosition target_020059b4
#define SetSoundEditorMode target_021f66a4
#define IsArrangementMode5 target_021f7928
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementMode1 target_021f7940
#define IsArrangementModeAtMost2 target_021f79a0
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define SelectArrangementSlot target_021f6df4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define IsArrangementBarEditable target_021f7a8c
#define GetArrangementBarX target_021f44b0
#define GetMessageString target_0200c3cc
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

extern "C" void GrabArrangementEndMarker(u8 *s, u8 *w) {
  if (!IsSoundOptionFlag5Clear(s) || IsArrangementMode5(s) || IsArrangementMode1(s) ||
      IsArrangementModeAtMost2(s))
    return;
  int tx = GetTouchPosition(target_020c97d8)[0],
      ty = GetTouchPosition(target_020c97d8)[1];
  int x = GetAbsoluteX(s + 0x108ec), y = GetAbsoluteY(s + 0x108ec);
  I(0x1c618) = tx - x;
  I(0x1c61c) = ty - y;
  if (I(0x1c618) < -8 || I(0x1c618) > 24 || I(0x1c61c) < -24 || I(0x1c61c) > -4)
    return;
  PlaySoundEffect(s + 0x25a0, 14);
  SetPromptTextImmediate(s, GetMessageString(target_021a2760, 0x170002));
  SetSpriteAnimationIndex(s + 0x109b4, 162);
  MemberCallbackRecord a = target_0220a244[53];
  a.encodedThisAdjustment -= 112;
  CB(w, 0x74) = a;
  MemberCallbackRecord b = target_0220a244[52];
  b.encodedThisAdjustment -= 112;
  CB(w, 0x5c) = b;
  s[0x22457] = 1;
  PlaySoundEffect(s + 0x25a0, 50);
  I(0x2244c) = 0;
  I(0x22450) = 0;
  s[0x22454] = 0;
  I(0x1c614) = I(0x1c610) = target_021a2c1c[2];
  for (int i = 0; i < target_021a2c1c[6]; ++i)
    (s + (i + 25) * 368)[0xe74a] = 3;
  s[0xc5ba] = 2;
  s[0x12dba] = 2;
  s[0x12f2a] = 2;
  s[0xa9ea] = 1;
  s[0xab5a] = 1;
  s[0xcbba] = 1;
  s[0xcd2a] = 1;
  SetSoundEditorMode(s, 4);
}
