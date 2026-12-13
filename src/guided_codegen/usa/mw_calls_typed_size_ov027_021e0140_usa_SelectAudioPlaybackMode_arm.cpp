/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordDjEffect ov027_021e0140_usa_SelectAudioPlaybackMode
#define LoadSoundBuffer target_020060e8
#define SetEntryAnimation target_02011960
#define StopSoundAndFreeBuffer target_020061c8
/* NAMES END */
#include "wwdiy/record_dj.h"
extern "C" {
/* data_020ca010, probably the sound manager. */
extern u8 target_020ca010[];
void SetEntryAnimation(void *, int, int), StopSoundAndFreeBuffer(u8 *),
    LoadSoundBuffer(u8 *, int);
}

/* Press handler of the four effect buttons: selects the button pressed
 * (animation 1) and unselects the one of the previous effect (animation
 * 0), then stops the sound output effect or starts the chosen one
 * (enum RecordDjEffect). */
extern "C" void SelectRecordDjEffect(RecordDj *dj, RecordDjSprite *button) {
  int selected = button->id - RECORD_DJ_EFFECT_BUTTON;
  for (int i = 0; i <= RECORD_DJ_EFFECTS - 1; i++) {
    if (i == selected)
      SetEntryAnimation(&dj->effectControls[i + RECORD_DJ_EFFECT_BUTTON], 0, 1);
    else if (i == dj->effect && selected != dj->effect)
      SetEntryAnimation(&dj->effectControls[i + RECORD_DJ_EFFECT_BUTTON], 0, 0);
  }
  dj->effect = selected;
  switch (selected) {
  case RECORD_DJ_EFFECT_OFF:
    StopSoundAndFreeBuffer(target_020ca010);
    break;
  case RECORD_DJ_EFFECT_DELAY:
    LoadSoundBuffer(target_020ca010, RECORD_DJ_SOUND_KIND_DELAY);
    break;
  case RECORD_DJ_EFFECT_NOISE_2:
    LoadSoundBuffer(target_020ca010, RECORD_DJ_SOUND_KIND_NOISE_2);
    break;
  case RECORD_DJ_EFFECT_NOISE_1:
  default:
    LoadSoundBuffer(target_020ca010, RECORD_DJ_SOUND_KIND_NOISE_1);
    break;
  }
}
