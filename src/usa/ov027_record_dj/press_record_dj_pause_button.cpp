#include "generated/prompt_positions.h"
#include "wwdiy/record_dj.h"
extern "C" {
/* Stops sequence players 11-15, the record's voices; touches no BG. */
void StopRecordDjVoices(RecordDj *);
}

/* Press handler of the pause button: stops the playback where it is and
 * the voices, and the button becomes the play button again
 * (RECORD_DJ_CB_PLAY). */
extern "C" void PressRecordDjPauseButton(RecordDj *dj, RecordDjSprite *button) {
  ShowButtonStateAndPlaySound((u8 *)dj, (u8 *)button, 0, 1, 0);
  RECORD_DJ_SET_CALLBACK(button->press, RECORD_DJ_CB_PLAY);
  dj->playing = 0;
  StopRecordDjVoices(dj);
}
