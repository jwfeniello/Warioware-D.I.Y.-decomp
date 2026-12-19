/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseArrangementVolumePicker ov018_021f2f34_usa_RefreshSoundSettingPreview
#define gSongSettingsLayout target_0220ad1c
#define MoveDisplayObjectTo target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define SaveSongUndoSnapshotFromSource target_021f46b4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
/* Layout records of songSettings (same format as the table at 0220b5dc). */
extern const ArrangementLayout gSongSettingsLayout[];
void SetSpriteAnimationIndex(u8 *, int), SetControlVisibility(MusicWidget *, int),
    MoveDisplayObjectTo(MusicWidget *, short, short, int, int);
}

extern "C" {
extern MusicSong *gMusicSong;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetPromptTextImmediate(ArrangementScene *, int),
    SaveSongUndoSnapshotFromSource(ArrangementScene *);
}

#define ANIM_MARKER_OFF 174 /* widgetsCE94[10], as ResetPanelCursorPositions sets it */

/* Closes the volume setting: shows prompt 0x130054, resets the setting controls and
 * moves widgetsA90C[2] and songSettings[1] back (as ResetPanelCursorPositions). If any pattern's volume for the current
 * track differs from savedVolume, it saves an undo snapshot. */
extern "C" void CloseArrangementVolumePicker(ArrangementScene *scene) {
  int same;
  int i;
  MusicSong *song;
  int count;
  SetPromptTextImmediate(scene, GetMessageString(gMessageBank, 0x130054));
  scene->gridFlags[0] = 0;
  scene->gridFlags[3] = 0;
  SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_OFF);
  scene->widgetsCE94[10].y = 110;
  SetControlVisibility(&scene->widgetsA90C[3], 0);
  short y = gSongSettingsLayout[1].y, x = gSongSettingsLayout[1].x;
  MoveDisplayObjectTo(&scene->widgetsA90C[2], x, y + 32, 8, 4);
  MoveDisplayObjectTo(&scene->songSettings[1], x, y, 8, 4);
  same = 1;
  song = gMusicSong;
  count = (u8)song->pattern_slots; /* (u8): retail reads it unsigned */
  i = 0;
  for (; i < count; i++) {
    int track = scene->pickerTrack;
    /* patterns[i].volume[track], read unsigned. Retail adds the track before
     * the field offset; the member form compiles differently. */
    if (((u8 *)&song->patterns[i] + track)[MUSIC_PATTERN_VOLUME_OFFSET] != scene->savedVolume[i]) {
      same = 0;
      break;
    }
  }
  if (!same)
    SaveSongUndoSnapshotFromSource(scene);
}
