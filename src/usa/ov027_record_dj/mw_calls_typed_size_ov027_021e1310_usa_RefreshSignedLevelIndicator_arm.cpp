/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRecordDjPitch ov027_021e1310_usa_RefreshSignedLevelIndicator
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/record_dj.h"
extern "C" void SetControlVisibility(void *, int);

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
