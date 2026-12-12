/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectVolumePickerOption ov018_021e73b8_usa_SelectFirstSoundSetting
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditTrack target_021a2c48
#define SetWidgetTextFromTable target_02037c78
#define RefreshTrackVolumeSprite target_021eb2a8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void SetWidgetTextFromTable(NoteEditor *, MusicWidget *, int), RefreshTrackVolumeSprite(NoteEditor *),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, int, int, int, int), PlaySoundEffect(MusicSound *, int);
}

#define SOUND_OPTION 14

/* Volume picker option handler: sets the volume index of the edited track
 * in the edited pattern to the pressed option's value. If it changed,
 * updates the option's text and the volume sprite, slides the cursor
 * (volumePicker[7]) onto the option and plays sound effect 14. */
extern "C" void SelectVolumePickerOption(NoteEditor *editor, MusicWidget *button) {
  MusicPattern *pattern = &gMusicEditSong->patterns[gMusicEditPatternIndex];
  int track = gMusicEditTrack;
  u8 value = button->value;
  /* Read through a u8 pointer, as the retail code does. */
  u8 *volume = (u8 *)pattern->volume;
  u8 old = volume[track];
  if (old == value)
    return;
  volume[track] = value;

  SetWidgetTextFromTable(editor, button, 0);
  RefreshTrackVolumeSprite(editor);
  MoveWidgetToAbsolutePositionAlt(&editor->volumePicker[7], button->x, button->y, 8, 4);
  PlaySoundEffect(&editor->soundEffects, SOUND_OPTION);
}
