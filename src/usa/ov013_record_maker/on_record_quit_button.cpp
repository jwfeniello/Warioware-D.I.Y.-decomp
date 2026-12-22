#include "generated/prompt_positions.h"
#include "wwdiy/record_home.h"
#include "wwdiy/decls/main_data.h"
extern "C" {
extern MemberCallbackRecord gRecordHomeHandlers[];
}

/* The Quit button: asks "Quit record editing?", or "Quit viewing record?"
 * while the record is read-only; yes goes on to HOME_HANDLER_ASK_SAVE. */
extern "C" void OnRecordQuitButton(RecordHome *home, RecordHomeSprite *button) {
  ShowButtonStateAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  if (gEditLock == RECORD_HOME_EDIT_READ_ONLY) {
    SizePromptToText((u8 *)home, home->windowFrame,
                    GetMessageString(gMessageBank, RECORD_HOME_MSG_QUIT_VIEWING), HOME_PROMPT_FIRST_TILE, 1,
                    HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  } else {
    SizePromptToText((u8 *)home, home->windowFrame,
                    GetMessageString(gMessageBank, RECORD_HOME_MSG_QUIT_EDITING), HOME_PROMPT_FIRST_TILE, 1,
                    HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  }
  MemberCallbackRecord onYes;
  onYes = gRecordHomeHandlers[HOME_HANDLER_ASK_SAVE];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)home, 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
