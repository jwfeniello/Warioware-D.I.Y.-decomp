/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseArrangementInstrumentPicker ov018_021f2d5c_usa_RefreshSoundColumnPreview
#define gSongSettingsLayout target_0220ad1c
#define MoveDisplayObjectTo target_0200f084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowBarTextThenDefault target_02039814
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gMusicSong target_021a2c1c
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define SlideHelpTextOut target_0203984c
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
void ShowBarTextThenDefault(ArrangementScene *, int),
    SaveSongUndoSnapshotFromSource(ArrangementScene *);
}

extern "C" void SlideHelpTextOut(ArrangementScene *);

#define ANIM_MARKER_OFF 174 /* widgetsCE94[10], as ResetPanelCursorPositions sets it */

/* Closes the instrument picker: shows the prompt for the melodic or rhythm
 * track, resets the picker controls and moves widgetsA90C[2]
 * and songSettings[1] back (as ResetPanelCursorPositions).
 * If any pattern's instrument (or drum kit) for pickerTrack differs
 * from savedInstrument, it saves an undo snapshot. */
extern "C" void CloseArrangementInstrumentPicker(ArrangementScene *scene) {
  int same;
  int i;
  MusicSong *song;
  int count;
  SlideHelpTextOut(scene);
  if (scene->pickerTrack != MUSIC_RHYTHM_TRACK)
    ShowBarTextThenDefault(scene, GetMessageString(gMessageBank, 0x130042));
  else
    ShowBarTextThenDefault(scene, GetMessageString(gMessageBank, 0x130043));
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
    /* patterns[i].instrument[track], read unsigned. Retail adds the track
     * before the field offset; the member form compiles differently. */
    if (((u8 *)&song->patterns[i] + track)[MUSIC_PATTERN_INSTRUMENT_OFFSET] != scene->savedInstrument[i]) {
      same = 0;
      break;
    }
  }
  if (!same)
    SaveSongUndoSnapshotFromSource(scene);
}
