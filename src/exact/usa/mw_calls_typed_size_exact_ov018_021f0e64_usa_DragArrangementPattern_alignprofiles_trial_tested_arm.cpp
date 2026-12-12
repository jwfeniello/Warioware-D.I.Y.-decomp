/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragArrangementPattern_021f0e64 ov018_021f0e64_usa_DragArrangementPattern_v0
#define gMusicSong target_021a2c1c
#define GetArrangementBarX target_021f44b0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetTouchPosition target_020059b4
#define SetControlVisibility target_0200ea20
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define SetEntryAnimation target_02011960
#define SetControlPositionAndRefresh target_0200ef44
#define HideEditorPanelWithMotion target_02039864
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define IsArrangementMode5 target_021f7928
#define IsArrangementBarEditable target_021f7a8c
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementMode1 target_021f7940
#define IsArrangementModeAtMost2 target_021f79a0
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define InitTempoTiming target_020346e8
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
struct W { u8 data[368]; }; /* 0x170-byte widget */
extern "C" {
extern MemberCallbackRecord target_0220a244[];
extern short target_0220b5de[];
extern const u8 target_0220b5dc[];
extern MusicSong *gMusicSong;
extern int target_021a2c24;
void HideEditorPanelWithMotion(u8 *), PlaySoundEffectAlt(void *, int), PlaySoundEffect(void *, int),
    SetSoundEditorMode(u8 *, int), SelectArrangementSlot(u8 *, int, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, unsigned short, int);
int IsArrangementMode5(u8 *), IsArrangementBarEditable(u8 *, int);
short GetArrangementBarX(u8 *, int), GetAbsoluteX(void *), GetAbsoluteY(void *);
}
#define I(o) (*(int *)(editor + (o)))
#define dst I(0x1c60c) /* slot the dragged pattern would be dropped on, -1 for none */
/* Pattern button of arrangement slot i (second set of slot widgets at 0xE66C). */
#define WIDGET(i) (&((W *)(editor + 0xe66c))[(i) + 25])
#define DROP_MARKER (editor + 0x12fbc)
extern "C" {
extern u8 target_020c97d8[];
unsigned short *GetTouchPosition(void *);
int IsSoundOptionFlag5Clear(u8 *), IsArrangementMode1(u8 *), IsArrangementModeAtMost2(u8 *);
void SetPromptTextImmediate(u8 *, int), SetSpriteAnimationIndex(void *, int);
}
extern "C" {
extern u8 target_021a2b75;
extern int target_021a2c0c;
void SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int), InitTempoTiming(void *, int);
}
extern "C" {
extern int target_021a2bfc;
void SetControlPositionAndRefresh(void *, short, short);
}

/* Moves the pattern button of the selected slot (target_021a2bfc) with the
 * touch (offset by editor fields 0x1C618/0x1C61C) and finds the drop target:
 * a slot whose button position (x from target_0220b5dc, y from
 * GetArrangementBarX) is within 10 pixels, else the position after slot
 * pattern_slots / 2 - 1 or after the last slot. The drop marker (0x12FBC) is
 * moved there and shown. With no target but the touch inside 4 < x < 252,
 * 16 < y < 152, the previous target and marker position are kept; otherwise
 * the target becomes -1 and the marker is hidden. Stores the touch at
 * 0x2244C/0x22450. */
extern "C" void DragArrangementPattern_021f0e64(u8 *editor) {
  int out;
  int x = GetTouchPosition(target_020c97d8)[0] - I(0x1c618), y = GetTouchPosition(target_020c97d8)[1] - I(0x1c61c);
  MoveWidgetToAbsolutePositionAlt(WIDGET(target_021a2bfc), x, y, 0, 4);
  int found = 0, move = 1;
  int cx = GetAbsoluteX(DROP_MARKER);
  int cy = GetAbsoluteY(DROP_MARKER);
  int xx;
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    xx = *(const short *)(target_0220b5dc + i * 64 + 0x642) - 10;
    int yy = GetArrangementBarX(editor, i);
    SetEntryAnimation(&((W *)(editor + 0xe66c))[i], 0, 0);
    if (x >= xx - 10 && x <= xx + 10 && y >= yy - 10 && y <= yy + 10) {
      cx = xx;
      cy = yy;
      dst = i;
      found = 1;
    }
  }
  if (!found) {
    out = 0;
    int n = ((unsigned)(u8)gMusicSong->pattern_slots >> 1);
    int xx = target_0220b5de[(n + 24) * 32] + 10;
    int yy = GetArrangementBarX(editor, n - 1);
    if (x < xx - 10)
      out = 1;
    if (x > xx + 10)
      out = 1;
    if (y < yy - 10)
      out = 1;
    if (y > yy + 10)
      out = 1;
    if (!out) {
      cx = xx;
      cy = yy;
      found = 1;
      dst = ((unsigned)(u8)gMusicSong->pattern_slots >> 1);
    } else {
      out = 0;
      int n = (u8)gMusicSong->pattern_slots;
      int xx = target_0220b5de[(n + 24) * 32] + 10;
      int yy = GetArrangementBarX(editor, n - 1);
      if (x < xx - 10)
        out = 1;
      if (x > xx + 10)
        out = 1;
      if (y < yy - 10)
        out = 1;
      if (y > yy + 10)
        out = 1;
      if (!out) {
        cx = xx;
        cy = yy;
        found = 1;
        dst = (u8)gMusicSong->pattern_slots;
      }
    }
  }
  if (x > 4 && x < 252 && y > 16 && y < 152) {
    if (!found)
      move = 0;
    found = 1;
  }
  if (!found)
    dst = -1;
  if (dst != -1) {
    if (move) {
      struct BF {
        u8 a : 3;
        u8 b : 1;
      };
      if (((BF *)(editor + 0x12fdc))->b)
        MoveWidgetToAbsolutePositionAlt(DROP_MARKER, cx, cy, 8, 4);
      else
        SetControlPositionAndRefresh(DROP_MARKER, cx, cy);
    }
    SetControlVisibility(DROP_MARKER, 1);
  } else
    SetControlVisibility(DROP_MARKER, 0);
  for (int i = 0; i < (u8)gMusicSong->pattern_slots; ++i) {
    if (i == target_021a2bfc) {
      u8 *w = (u8 *)WIDGET(i);
      *(unsigned short *)(w + 0x164) &= ~0xc00;
      w[0xde] = 0;
    } else
      (editor + (i + 25) * 368)[0xe74a] = 3;
    (editor + i * 368)[0xe74a] = 3;
  }
  editor[0xc5ba] = 2;
  editor[0x1309a] = 1;
  I(0x2244c) = x;
  I(0x22450) = y;
}
