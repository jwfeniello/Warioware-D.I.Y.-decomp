/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRecordDjPlayButton ov027_021e0684_usa_UpdateSceneControls
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_dj.h"

/* Press handler of the play button: starts the playback, and the button
 * becomes the pause button (RECORD_DJ_CB_PAUSE). */
extern "C" void PressRecordDjPlayButton(RecordDj *dj, RecordDjSprite *button) {
  ActivateButtonAndPlaySound((u8 *)dj, (u8 *)button, 1, 1, 2);
  RECORD_DJ_SET_CALLBACK(button->press, RECORD_DJ_CB_PAUSE);
  dj->playing = 1;
}
