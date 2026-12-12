/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DropArrangementEndMarker ov018_021f0c54_usa_DropArrangementEndMarker
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetSoundEditorMode target_021f66a4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetArrangementBarX target_021f44b0
#define SetSpriteAnimationIndex target_0200aa2c
#define SelectSoundPattern target_021f6550
#define SaveSongUndoSnapshot target_021f4584
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSoundPatternHighlights target_021f4510
#define SelectArrangementSlot target_021f6df4
#define IsArrangementMode5 target_021f7928
#define IsArrangementBarEditable target_021f7a8c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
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
void SetSpriteAnimationIndex(void *, int), SelectSoundPattern(u8 *, int),
    SaveSongUndoSnapshot(u8 *), UpdateSongLengthTimeDigits(u8 *), UpdatePlaybackTimeDigits(u8 *),
    UpdateSoundPatternHighlights(u8 *);
}

extern "C" void DropArrangementEndMarker(u8 *s, u8 *w) {
  HideEditorPanelWithMotion(s);
  CB(w, 0x74) = target_020bfc00;
  CB(w, 0x5c) = target_020bfc00;
  PlaySoundEffectAlt(s + 0x25a0, 1);
  PlaySoundEffect(s + 0x25a0, 51);
  for (int i = 0; i < target_021a2c1c[6]; ++i)
    (s + (i + 25) * 368)[0xe74a] = 0;
  s[0xc5ba] = 0;
  s[0x12dba] = 0;
  s[0x12f2a] = 0;
  s[0xa9ea] = 0;
  s[0xab5a] = 0;
  s[0xcbba] = 0;
  s[0xcd2a] = 0;
  int at = I(0x1c614);
  short x = target_0220b5de[(at + 24) * 32];
  int y = GetArrangementBarX(s, at - 1) - 9;
  MoveWidgetToAbsolutePositionAlt(s + 0x108ec, x + 8, y, 8, 4);
  MemberCallbackRecord cb = target_0220a244[51];
  cb.encodedThisAdjustment -= 112;
  CB(s, 0x109a0) = cb;
  SetSpriteAnimationIndex(s + 0x109b4, 161);
  s[0x58] |= 128;
  SetSoundEditorMode(s, 0);
  SelectSoundPattern(s, I(0x1c614) - 1);
  if (I(0x1c614) != target_021a2c1c[2]) {
    SaveSongUndoSnapshot(s);
    target_021a2c1c[2] = I(0x1c614);
    UpdateSongLengthTimeDigits(s);
    UpdatePlaybackTimeDigits(s);
    UpdateSoundPatternHighlights(s);
  }
}
