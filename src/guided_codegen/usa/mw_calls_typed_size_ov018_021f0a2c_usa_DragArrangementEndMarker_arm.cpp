/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragArrangementEndMarker ov018_021f0a2c_usa_DragArrangementEndMarker
#define GetTouchPosition target_020059b4
#define gMusicSong target_021a2c1c
#define SelectArrangementSlot target_021f6df4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetArrangementBarX target_021f44b0
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define InitTempoTiming target_020346e8
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
/* One 368-byte widget in one of the editor's widget arrays. */
struct W {
  u8 data[368];
};
extern "C" {
extern const u8 target_0220b5dc[];
extern MusicSong *gMusicSong;
void SelectArrangementSlot(u8 *, int, int),
    MoveWidgetToAbsolutePositionAlt(void *, short, short, unsigned short, int);
short GetArrangementBarX(u8 *, int);
}
/* Editor fields by offset. */
#define I(o) (*(int *)(editor + (o)))
#define S(o) (*(short *)(editor + (o)))
#define GRAB_OFFSET_X I(0x1c618)       /* touch position inside the grabbed widget */
#define GRAB_OFFSET_Y I(0x1c61c)
#define END_MARKER_COUNT I(0x1c614)    /* pattern count the marker points at */
extern "C" {
extern u8 target_020c97d8[];
unsigned short *GetTouchPosition(void *);
}
extern "C" {
extern u8 target_021a2b75;
extern int target_021a2c0c;
void SetEntryAnimation(void *, int, int), SetControlVisibility(void *, int),
    InitTempoTiming(void *, int);
}

/* Follows the touch while the song's end marker is dragged: the marker snaps
 * to the bar slot under it (END_MARKER_COUNT becomes slot + 1), that slot is
 * selected, playback timing is reset to its first step, and the marker widget
 * moves to the touch position. */
extern "C" void DragArrangementEndMarker(u8 *editor) {
  int x = GetTouchPosition(target_020c97d8)[0] - GRAB_OFFSET_X;
  int y = GetTouchPosition(target_020c97d8)[1] - GRAB_OFFSET_Y;
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    /* Same table as target_0220b5de: x of widget id slot + 25. */
    int barX = *(const short *)(target_0220b5dc + slot * 64 + 0x642);
    int barY = GetArrangementBarX(editor, slot) - 8;
    SetEntryAnimation(&((W *)(editor + 0xe66c))[slot], 0, 0);
    if (x >= barX - 9 && x <= barX + 9 && y >= barY - 18 && y <= barY + 18)
      END_MARKER_COUNT = slot + 1;
  }
  SelectArrangementSlot(editor, END_MARKER_COUNT - 1, 0);
  S(0xda28) = 32;
  S(0xda2a) = 51;
  S(0xdb98) = 32;
  S(0xdb9a) = 51;
  S(0xdd08) = 31;
  if (target_021a2b75)
    S(0xdd0a) = target_021a2c0c * 20 + 70;
  else if (editor[0x1c5d0] && editor[0x1c5d2])
    S(0xdd0a) = I(0x209ec) * 20 + 70;
  else
    S(0xdd0a) = 110;
  for (int i = 0; i < 5; ++i)
    SetControlVisibility(&((W *)(editor + 0xce94))[i + 11], 0);
  editor[0xda40] &= ~4;
  editor[0xdbb0] &= ~4;
  InitTempoTiming(editor + 0x1c5e4, (END_MARKER_COUNT - 1) * MUSIC_STEPS);
  MoveWidgetToAbsolutePositionAlt(editor + 0x108ec, x, y, 0, 4);
  I(0x2244c) = x; /* last drag position */
  I(0x22450) = y;
}
