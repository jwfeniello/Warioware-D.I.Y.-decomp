/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSoundColumnPreview ov018_021f2d5c_usa_RefreshSoundColumnPreview
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define HideElementAtD4C target_0203984c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music.h"
extern "C" {
extern const short target_0220ad1c[];
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(u8 *, int),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}

extern "C" {
extern MusicSong *gMusicSong;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetPromptTextImmediate(u8 *, int), SaveSongUndoSnapshotFromSource(u8 *);
}

extern "C" void HideElementAtD4C(u8*);

/* Editor fields by offset. */
#define CURRENT_TRACK (*(int *)(editor + 0x209ec)) /* 0-3 melodic, 4 rhythm */
/* Copy of instrument[CURRENT_TRACK] (drum_kit for the rhythm track) of each
 * pattern, probably taken when the instrument picker opened. */
#define SAVED_INSTRUMENTS (editor + 0x20a00)

/* Closes the instrument picker: shows the prompt for the melodic or rhythm
 * track, resets the picker controls and moves two widgets back into place.
 * If any pattern's instrument (or drum kit) for the current track differs
 * from SAVED_INSTRUMENTS, it saves an undo snapshot. */
extern "C" void RefreshSoundColumnPreview(u8 *editor) {
  int same;
  int i;
  MusicSong *song;
  int count;
  HideElementAtD4C(editor);
  if (CURRENT_TRACK != 4)
    SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x130042));
  else
    SetPromptTextImmediate(editor, GetMessageString(gMessageBank, 0x130043));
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
    /* patterns[i].instrument[track], read unsigned. Retail adds the track
     * before the field offset; the member form compiles differently. */
    if (((u8 *)&song->patterns[i] + track)[MUSIC_PATTERN_INSTRUMENT_OFFSET] != SAVED_INSTRUMENTS[i]) {
      same = 0;
      break;
    }
  }
  if (!same)
    SaveSongUndoSnapshotFromSource(editor);
}
