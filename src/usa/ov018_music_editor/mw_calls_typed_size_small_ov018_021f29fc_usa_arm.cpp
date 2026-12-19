/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementPickerKind ov018_021f29fc_usa_call
#define MoveDisplayObjectTo target_0200f084
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/music_editor.h"

extern "C" {
void MoveDisplayObjectTo(MusicWidget *, int x, int y, int, int);
void PlaySoundEffect(MusicSound *, int);
}

#define FIRST_KIND_OPTION 6  /* trackPicker[6 + kind] chooses instrument, volume or pan */
#define SOUND_SELECT 14

/* Press handler of the three settings beside the arrangement scene's track
 * selector (trackPicker[6] instrument, [7] volume, [8] pan): chooses which
 * one the picker changes and slides the marker onto it. */
extern "C" void SelectArrangementPickerKind(ArrangementScene *scene, MusicWidget *option) {
  int kind = option->value - FIRST_KIND_OPTION;
  if (scene->pickerKind != kind) {
    scene->pickerKind = kind;
    MoveDisplayObjectTo(&scene->trackPicker[12], option->x, option->y, 8, 4);
    PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
  }
}
