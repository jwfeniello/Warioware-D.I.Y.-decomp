/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskDiscardRecordChanges ov013_021e1470_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/record_home.h"
extern "C" {
extern MemberCallbackRecord gRecordHomeHandlers[];
}

/* The "no" of "Save?" when quitting (HOME_HANDLER_ASK_DISCARD): asks
 * "Your changes will not be saved. OK?"; yes leaves without saving
 * (HOME_HANDLER_LEAVE_NOW), no asks "Quit record editing?" again. */
extern "C" void AskDiscardRecordChanges(RecordHome *home) {
  SizePromptToText((u8 *)home, home->windowFrame,
                  GetMessageString(gMessageBank, RECORD_HOME_MSG_DISCARD), HOME_PROMPT_FIRST_TILE, 1,
                  HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  MemberCallbackRecord onYes, onNo;
  onNo = gRecordHomeHandlers[HOME_HANDLER_ASK_QUIT_EDITING];
  onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onYes = gRecordHomeHandlers[HOME_HANDLER_LEAVE_NOW];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)home, 0, onYes, onNo, gNoCallback, gNoCallback,
                  gNoCallback);
}
