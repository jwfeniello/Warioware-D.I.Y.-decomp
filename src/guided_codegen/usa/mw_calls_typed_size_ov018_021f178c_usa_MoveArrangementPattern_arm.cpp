/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveArrangementPattern ov018_021f178c_usa_MoveArrangementPattern
#define gArrangementSelectedSlot target_021a2bfc
#define SetArrangementMode target_021f66a4
#define MoveSongPattern target_021f7238
#define DoNothing_021f5ba0 target_021f5ba0
#define gMusicSong target_021a2c1c
#define gArrangementLayout target_0220b5dc
#define SaveSongUndoSnapshot target_021f4584
#define MoveArrangementPlaybackToSlot target_021f6550
#define PositionSoundPatternCursor target_021f3460
#define BuildSoundPatternBeatMasks target_021f6f18
#define RefreshArrangementBarImages target_021f3560
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdatePlaybackTimeDigits target_021f374c
#define SetArrangementStripSpritePosition target_021f4464
#define SelectArrangementSlot target_021f6df4
#define GetArrangementBarY target_021f44b0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MusicSong *gMusicSong;
extern int gArrangementSelectedSlot; /* selected slot */
extern const ArrangementLayout gArrangementLayout[];
void SetArrangementMode(ArrangementScene *, int), SaveSongUndoSnapshot(ArrangementScene *),
    MoveSongPattern(ArrangementScene *, int, int), MoveArrangementPlaybackToSlot(ArrangementScene *, int),
    PositionSoundPatternCursor(ArrangementScene *, int), BuildSoundPatternBeatMasks(ArrangementScene *),
    RefreshArrangementBarImages(ArrangementScene *), DoNothing_021f5ba0(ArrangementScene *, int),
    UpdateSongLengthTimeDigits(ArrangementScene *), UpdatePlaybackTimeDigits(ArrangementScene *),
    SetArrangementStripSpritePosition(ArrangementScene *, int, short, short),
    SelectArrangementSlot(ArrangementScene *, int, int);
short GetArrangementBarY(ArrangementScene *, int);
}

/* Ends a drag of a slot bar (`bar` loses its callback; bit 7 of flags58
 * and barDragActive are cleared). If it was dropped on a slot, saves an
 * undo snapshot, moves the pattern from dragSlot to dropSlot
 * (MoveSongPattern), selects it at its new position and refreshes the
 * beat masks, bar images, time digits and the bar positions; otherwise it
 * only returns to ARRANGE_NORMAL. */
extern "C" void MoveArrangementPattern(ArrangementScene *scene, MusicWidget *bar) {
  scene->flags58 &= ~128;
  scene->barDragActive = 0;
  *(MemberCallbackRecord *)&bar->callback = gNoCallback;
  int to = scene->dropSlot;
  if (to == -1) {
    SetArrangementMode(scene, ARRANGE_NORMAL);
    return;
  }
  SaveSongUndoSnapshot(scene);
  MoveSongPattern(scene, scene->dragSlot, scene->dropSlot);
  to = scene->dropSlot;
  /* Moving down: the slots in between shifted up by one. */
  if (scene->dragSlot < to)
    gArrangementSelectedSlot = to - 1;
  else
    gArrangementSelectedSlot = to;
  MoveArrangementPlaybackToSlot(scene, gArrangementSelectedSlot);
  PositionSoundPatternCursor(scene, 1);
  BuildSoundPatternBeatMasks(scene);
  RefreshArrangementBarImages(scene);
  DoNothing_021f5ba0(scene, gArrangementSelectedSlot);
  UpdateSongLengthTimeDigits(scene);
  UpdatePlaybackTimeDigits(scene);
  SetArrangementMode(scene, ARRANGE_NORMAL);
  for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
    short y = GetArrangementBarY(scene, slot); /* the bar's y */
    short x = gArrangementLayout[ARRANGE_SLOT_WIDGETS + slot].x;
    SetArrangementStripSpritePosition(scene, slot, x, y);
  }
  SelectArrangementSlot(scene, gArrangementSelectedSlot, 0);
  DoNothing_021f5ba0(scene, gArrangementSelectedSlot);
}
