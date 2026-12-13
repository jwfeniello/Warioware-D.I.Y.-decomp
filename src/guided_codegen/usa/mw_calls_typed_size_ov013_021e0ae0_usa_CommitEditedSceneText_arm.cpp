/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitEditedSceneText_021e0ae0 ov013_021e0ae0_usa_CommitEditedSceneText
#define GetKeyboardResult target_0203b55c
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define DrawRecordTitle target_021e1df0
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern SceneCallback gRecordHomeHandlers[];
void GetKeyboardResult(Keyboard *, char *, int), DrawRecordTitle(RecordHome *),
    RestartControlAnimation(Keyboard *, int), SetAnimationActive(MenuSprite *, int),
    PlaySoundEffect(u8 *, int);
}

/* The title's last byte: the title is at most 24 bytes. */
#define TITLE_END 24

/* The keyboard's OK (HOME_HANDLER_NAME_CONFIRMED): writes the typed text
 * to a local buffer (not used further) and into the record's title, redraws
 * the title, and closes the keyboard (HOME_HANDLER_NAME_DONE when its
 * animation ends) with its cancel and random buttons turned off. */
extern "C" void CommitEditedSceneText_021e0ae0(RecordHome *home) {
  char text[25];
  GetKeyboardResult(&home->keyboard, text, 0);
  RecordFile *record = (RecordFile *)gSaveManagerHigh.writeRecord;
  record->title[TITLE_END] = 0;
  GetKeyboardResult(&home->keyboard, record->title, 0);
  DrawRecordTitle(home);
  RestartControlAnimation(&home->keyboard, 8);
  SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_NAME_DONE];
  onDone.adjust -= SCENE_CALLBACK_ADJUST;
  home->keyboard.list.done = onDone;
  SetAnimationActive(&home->keyboard.cancelButton, 0);
  SetAnimationActive(&home->keyboard.randomButton, 0);
  HOME_WIDGET_ACTIVE_FLAGS(home) &= ~1;
}
