/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveArrangementPattern ov018_021f178c_usa_MoveArrangementPattern
#define SetSoundEditorMode target_021f66a4
#define MoveSongRecord target_021f7238
#define DoNothing_021f5ba0 target_021f5ba0
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshot target_021f4584
#define SelectSoundPattern target_021f6550
#define PositionSoundPatternCursor target_021f3460
#define BuildSoundPatternBeatMasks target_021f6f18
#define RefreshArrangementBarImages target_021f3560
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define SetArrangementStripSpritePosition target_021f4464
#define SelectArrangementSlot target_021f6df4
#define GetArrangementBarX target_021f44b0
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music.h"
extern "C" {
extern MusicSong *gMusicSong;
extern int target_021a2bfc; /* probably the currently selected slot */
extern u8 target_0220b5dc[];
void SetSoundEditorMode(u8 *, int), SaveSongUndoSnapshot(u8 *, int, int),
    MoveSongRecord(u8 *, int, int), SelectSoundPattern(u8 *, int),
    PositionSoundPatternCursor(u8 *, int), BuildSoundPatternBeatMasks(u8 *), RefreshArrangementBarImages(u8 *),
    DoNothing_021f5ba0(u8 *, int), UpdateSongLengthTimeDigits(u8 *), UpdatePlaybackTimeDigits(u8 *),
    SetArrangementStripSpritePosition(u8 *, int, short, short), SelectArrangementSlot(u8 *, int, int);
short GetArrangementBarX(u8 *, int);
}
/* Editor fields by offset. */
#define DRAG_FROM_SLOT (*(int *)(editor + 0x1c608)) /* bar slot a drag started from */
#define TARGET_SLOT (*(int *)(editor + 0x1c60c))    /* slot under the touch, -1 for none */

/* Ends a drag of an arrangement bar. If it was dropped on a slot, saves an
 * undo snapshot, moves the pattern from DRAG_FROM_SLOT to TARGET_SLOT
 * (MoveSongRecord), selects it at its new position and refreshes the bars,
 * the length/time displays and the strip sprite positions. */
extern "C" void MoveArrangementPattern(u8 *editor, u8 *widget) {
  editor[88] &= ~128;
  editor[0x22456] = 0; /* bar drag active */
  *(MemberCallbackRecord *)(widget + 180) = target_020bfc00;
  int to = TARGET_SLOT;
  if (to == -1) {
    SetSoundEditorMode(editor, 0);
    return;
  }
  SaveSongUndoSnapshot(editor, -1, to);
  MoveSongRecord(editor, DRAG_FROM_SLOT, TARGET_SLOT);
  to = TARGET_SLOT;
  /* Moving down: the slots in between shifted up by one. */
  if (DRAG_FROM_SLOT < to)
    target_021a2bfc = to - 1;
  else
    target_021a2bfc = to;
  SelectSoundPattern(editor, target_021a2bfc);
  PositionSoundPatternCursor(editor, 1);
  BuildSoundPatternBeatMasks(editor);
  RefreshArrangementBarImages(editor);
  DoNothing_021f5ba0(editor, target_021a2bfc);
  UpdateSongLengthTimeDigits(editor);
  UpdatePlaybackTimeDigits(editor);
  SetSoundEditorMode(editor, 0);
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    short y = GetArrangementBarX(editor, slot);
    /* x of widget id slot + 25 (same table as target_0220b5de). */
    short x = *(short *)(target_0220b5dc + slot * 64 + 0x642);
    SetArrangementStripSpritePosition(editor, slot, x, y);
  }
  SelectArrangementSlot(editor, target_021a2bfc, 0);
  DoNothing_021f5ba0(editor, target_021a2bfc);
}
