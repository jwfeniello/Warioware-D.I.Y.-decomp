/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordDjPauseButton ov027_021e06e0_usa_ConfigureSceneControl
#define StopRecordDjVoices target_021e0fd8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_dj.h"
extern "C" {
/* Stops sequence players 11-15, the record's voices; touches no BG. */
void StopRecordDjVoices(RecordDj *);
}

/* Press handler of the pause button: stops the playback where it is and
 * the voices, and the button becomes the play button again
 * (RECORD_DJ_CB_PLAY). */
extern "C" void PressRecordDjPauseButton(RecordDj *dj, RecordDjSprite *button) {
  ActivateButtonAndPlaySound((u8 *)dj, (u8 *)button, 0, 1, 0);
  RECORD_DJ_SET_CALLBACK(button->press, RECORD_DJ_CB_PLAY);
  dj->playing = 0;
  StopRecordDjVoices(dj);
}
