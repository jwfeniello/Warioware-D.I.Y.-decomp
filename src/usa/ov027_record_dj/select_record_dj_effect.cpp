#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
/* data_020ca010, probably the sound manager. */
extern u8 gSound[];
void SetStreamEffect(u8 *, int);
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
    StopStreamEffect(gSound);
    break;
  case RECORD_DJ_EFFECT_DELAY:
    SetStreamEffect(gSound, RECORD_DJ_SOUND_KIND_DELAY);
    break;
  case RECORD_DJ_EFFECT_NOISE_2:
    SetStreamEffect(gSound, RECORD_DJ_SOUND_KIND_NOISE_2);
    break;
  case RECORD_DJ_EFFECT_NOISE_1:
  default:
    SetStreamEffect(gSound, RECORD_DJ_SOUND_KIND_NOISE_1);
    break;
  }
}
