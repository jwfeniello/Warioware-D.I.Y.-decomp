#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
extern "C" {
extern u8 target_0219f010[];
extern SceneCallback gRecordHomeHandlers[];
int PickSavingMessage(RecordHome *);
void ShowPromptPlain(u8 *, MenuPromptSprite *, MemberCallbackRecord),
    StartSaveJob(MenuPromptSprite *, int);
}


/* The saving window's style, passed to StartSaveJob (meaning not
 * known; RECORD_HOME_EDIT_2 uses the second). */
#define SAVING_WINDOW_STYLE 9
#define SAVING_WINDOW_STYLE_2 11

/* "Save?" when quitting, yes (HOME_HANDLER_SAVE_AND_LEAVE): opens the
 * saving window without buttons, showing "Saving record!" or a break
 * reminder, plays the saving sound and sets the busy flag; when the window
 * is done the screen leaves (HOME_HANDLER_SAVED_LEAVE). */
extern "C" void OpenSavingWindowThenLeave(RecordHome *home) {
  int message = GetMessageString(gMessageBank, PickSavingMessage(home));
  SizePromptToText((u8 *)home, home->windowFrame, message, HOME_PROMPT_FIRST_TILE, 1,
                   HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  ShowPromptPlain((u8 *)home, &home->savingWindow, gNoCallback);
  SetSpriteAnimationIndex(home->savingWindow.sprite.image, HOME_SAVING_ANIMATION);
  SceneCallback onDone = gRecordHomeHandlers[HOME_HANDLER_SAVED_LEAVE];
  onDone.adjust -= SCENE_CALLBACK_ADJUST;
  home->savingWindow.sprite.done = onDone;
  switch (gEditLock) {
  case RECORD_HOME_EDIT_FREE:
  case RECORD_HOME_EDIT_LESSON:
    StartSaveJob(&home->savingWindow, SAVING_WINDOW_STYLE);
    break;
  case RECORD_HOME_EDIT_2:
    StartSaveJob(&home->savingWindow, SAVING_WINDOW_STYLE_2);
    break;
  }
  PlaySoundEffect(&home->effectSound, HOME_SOUND_SAVING);
  target_0219f010[HOME_SYSTEM_BUSY] = 1;
}
