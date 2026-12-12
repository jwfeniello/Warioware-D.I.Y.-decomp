/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSecondSoundSetting ov018_021e75ac_usa_SelectSecondSoundSetting
#define gMusicEditTrack target_021a2c48
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffect target_02005ba4
#define ApplyTrackVolumeToChannel target_021ebce4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
extern MusicSong *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
}
extern "C" {
void SetWidgetTextFromTable(NoteEditor *, MusicWidget *, int),
    MoveWidgetToAbsolutePositionAlt(MusicWidget *, int, int, int, int), PlaySoundEffect(MusicSound *, int),
    ApplyTrackVolumeToChannel(NoteEditor *, int);
}

#define SOUND_OPTION 14

/* The comparison goes through this helper: a plain `==` assigns the
 * registers differently. */
template <class A, class B> inline bool equalTo(const A &left, const B &right) {
  return left == right;
}

/* Pan picker option handler: if the pressed option's value differs from
 * the pan index of the edited track in the edited pattern, updates the
 * option's text, stores the value, slides the cursor (panPicker[7]) onto
 * the option, applies the track's settings to its channel and plays sound
 * effect 14. */
extern "C" void SelectSecondSoundSetting(NoteEditor *editor, MusicWidget *button) {
  /* The pan byte is read unsigned, as the retail code does. */
  if (equalTo(((u8 *)gMusicEditSong->patterns[gMusicEditPatternIndex].pan)[gMusicEditTrack], button->value))
    return;
  SetWidgetTextFromTable(editor, button, 0);
  gMusicEditSong->patterns[gMusicEditPatternIndex].pan[gMusicEditTrack] = button->value;
  MoveWidgetToAbsolutePositionAlt(&editor->panPicker[7], button->x, button->y, 8, 4);
  ApplyTrackVolumeToChannel(editor, gMusicEditTrack);
  PlaySoundEffect(&editor->soundEffects, SOUND_OPTION);
}
