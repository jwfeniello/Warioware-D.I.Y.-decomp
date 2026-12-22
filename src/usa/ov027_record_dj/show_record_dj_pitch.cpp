#include "wwdiy/record_dj.h"
#include "wwdiy/decls/main_graphics.h"

/* Shows the pitch on the lamps above the pitch knob: the lamp for 0 is
 * always lit, and for a pitch of n semitones the n lamps on its side. */
extern "C" void ShowRecordDjPitch(RecordDj *dj) {
  for (int i = 0; i < RECORD_DJ_PITCH_LAMP_COUNT; i++)
    SetControlVisibility(&dj->controls[i + RECORD_DJ_PITCH_LAMPS], 0);
  SetControlVisibility(&dj->controls[RECORD_DJ_PITCH_ZERO], 1);
  if (dj->pitch > 0) {
    for (int i = 0; i < dj->pitch; i++)
      SetControlVisibility(&dj->controls[i + RECORD_DJ_PITCH_ZERO + 1], 1);
  } else if (dj->pitch < 0) {
    for (int i = 0; i > dj->pitch; i--)
      SetControlVisibility(&dj->controls[i + RECORD_DJ_PITCH_ZERO - 1], 1);
  }
}
