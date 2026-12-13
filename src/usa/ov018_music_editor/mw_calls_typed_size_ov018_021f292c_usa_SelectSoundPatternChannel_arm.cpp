/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementPickerTrack ov018_021f292c_usa_SelectSoundPatternChannel
#define SetEntryAnimation target_02011960
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
void MoveWidgetToAbsolutePositionAlt(MusicWidget *, short, short, int, int),
    SetEntryAnimation(MusicWidget *, int, int), SetSpriteAnimationIndex(u8 *, int),
    PlaySoundEffect(MusicSound *, int);
}

#define SOUND_SELECT 14
#define ANIM_MARKER_ON 176 /* widgetsCE94[10], as RestoreSoundControlGrid sets it */

/* Track option handler of the picker panel trackPickerList: if `option` (value
 * 0-4) is not the current pickerTrack, makes it the picker track, slides
 * the cursor trackPicker[5] onto the option, sets trackPicker[9]'s
 * animation to 0 for a melodic track or 3 for the rhythm track, moves the
 * track marker widgetsCE94[10] to the track's row while gridFlags[2] is
 * set, and plays sound 14. */
extern "C" void SelectArrangementPickerTrack(ArrangementScene *scene, MusicWidget *option) {
  if (scene->pickerTrack == option->value)
    return;
  scene->pickerTrack = option->value;
  MoveWidgetToAbsolutePositionAlt(&scene->trackPicker[5], option->x, option->y, 8, 4);
  if (scene->pickerTrack != MUSIC_RHYTHM_TRACK)
    SetEntryAnimation(&scene->trackPicker[9], 0, 0);
  else
    SetEntryAnimation(&scene->trackPicker[9], 0, 3);
  if (scene->gridFlags[2]) {
    SetSpriteAnimationIndex(scene->widgetsCE94[10].image, ANIM_MARKER_ON);
    scene->widgetsCE94[10].y = scene->pickerTrack * 20 + 70;
  }
  PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
}
