#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern SceneCallback gRecordHomeHandlers[];
void GetKeyboardResult(Keyboard *, char *, int), DrawRecordTitle(RecordHome *),
    StartMotionDelay(Keyboard *, int), SetMotionReverse(MenuSprite *, int),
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
  StartMotionDelay(&home->keyboard, 8);
  SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_NAME_DONE];
  onDone.adjust -= SCENE_CALLBACK_ADJUST;
  home->keyboard.list.done = onDone;
  SetMotionReverse(&home->keyboard.cancelButton, 0);
  SetMotionReverse(&home->keyboard.randomButton, 0);
  HOME_WIDGET_ACTIVE_FLAGS(home) &= ~1;
}
