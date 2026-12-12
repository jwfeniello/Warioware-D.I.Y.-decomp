/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSoundSettingPreview_021f2f34 ov018_021f2f34_usa_RefreshSoundSettingPreview
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SaveSongUndoSnapshotFromSource target_021f46b4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern short target_0220ad1c[];
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}

extern "C" {
extern MusicSong *gMusicSong;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetPromptTextImmediate(u8 *, int), SaveSongUndoSnapshotFromSource(u8 *);
}

/* Editor fields by offset. */
#define CURRENT_TRACK (*(int *)(editor + 0x209ec)) /* 0-3 melodic, 4 rhythm */
/* Copy of volume[CURRENT_TRACK] of each pattern, probably taken when the
 * volume setting opened. */
#define SAVED_VOLUMES (editor + 0x20a18)

/* Closes the volume setting: shows prompt 0x130054, resets the setting controls and
 * moves two widgets back into place. If any pattern's volume for the current
 * track differs from SAVED_VOLUMES, it saves an undo snapshot. */
extern "C" void RefreshSoundSettingPreview_021f2f34(u8 *editor) {
  int same;
  int i;
  MusicSong *song;
  int count;
  SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x130054));
  editor[0x1c5d0] = 0;
  editor[0x1c5d3] = 0;
  SetSpriteAnimationIndex(editor + 0xddbc, 174);
  *(short *)(editor + 0xdd0a) = 110;
  SetControlVisibility(editor + 0xad5c, 0);
  short y = target_0220ad1c[34], x = target_0220ad1c[33];
  MoveWidgetToAbsolutePositionAlt(editor + 0xabec, x, y + 32, 8, 4);
  MoveWidgetToAbsolutePositionAlt(editor + 0xb114, x, y, 8, 4);
  same = 1;
  song = gMusicSong;
  count = (u8)song->pattern_slots; /* (u8): retail reads it unsigned */
  i = 0;
  for (; i < count; i++) {
    int track = CURRENT_TRACK;
    /* patterns[i].volume[track], read unsigned. Retail adds the track before
     * the field offset; the member form compiles differently. */
    if (((u8 *)&song->patterns[i] + track)[MUSIC_PATTERN_VOLUME_OFFSET] != SAVED_VOLUMES[i]) {
      same = 0;
      break;
    }
  }
  if (!same)
    SaveSongUndoSnapshotFromSource(editor);
}
