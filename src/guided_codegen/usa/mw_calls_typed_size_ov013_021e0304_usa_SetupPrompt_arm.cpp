/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRecordQuitButton ov013_021e0304_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern int gEditLock;
extern MemberCallbackRecord gRecordHomeHandlers[];
}

/* The Quit button: asks "Quit record editing?", or "Quit viewing record?"
 * while the record is read-only; yes goes on to HOME_HANDLER_ASK_SAVE. */
extern "C" void OnRecordQuitButton(RecordHome *home, RecordHomeSprite *button) {
  ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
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
