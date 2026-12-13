/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRecordNameCancelled ov013_021e0c78_usa_UpdateSceneControls
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern SceneCallback gRecordHomeHandlers[];
void SetAnimationActive(MenuSprite *, int);
void RestartControlAnimation(Keyboard *, int);
}

/* The keyboard's cancel (HOME_HANDLER_NAME_CANCELLED): closes the keyboard
 * (HOME_HANDLER_KEYBOARD_CLOSED when its animation ends) with its OK and
 * random buttons turned off; the title is kept. */
extern "C" void OnRecordNameCancelled(RecordHome *home) {
  RestartControlAnimation(&home->keyboard, 8);
  {
    SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_KEYBOARD_CLOSED];
    onDone.adjust -= SCENE_CALLBACK_ADJUST;
    home->keyboard.list.done = onDone;
  }
  SetAnimationActive(&home->keyboard.okButton, 0);
  SetAnimationActive(&home->keyboard.randomButton, 0);
  HOME_WIDGET_ACTIVE_FLAGS(home) = (HOME_WIDGET_ACTIVE_FLAGS(home) & ~1);
}
