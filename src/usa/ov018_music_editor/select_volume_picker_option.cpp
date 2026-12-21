typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void ShowButtonHint(NoteEditor *, MusicWidget *, int), RefreshTrackVolumeSprite(NoteEditor *),
    MoveDisplayObjectTo(MusicWidget *, int, int, int, int), PlaySoundEffect(MusicSound *, int);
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

  ShowButtonHint(editor, button, 0);
  RefreshTrackVolumeSprite(editor);
  MoveDisplayObjectTo(&editor->volumePicker[7], button->x, button->y, 8, 4);
  PlaySoundEffect(&editor->soundEffects, SOUND_OPTION);
}
