/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskQuitRecordEditing ov013_021e10ac_usa_SetupPrompt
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

/* Asks "Quit record editing?" again (HOME_HANDLER_ASK_QUIT_EDITING, the
 * "no" of the discard prompt); yes goes on to HOME_HANDLER_ASK_SAVE_28. */
extern "C" void AskQuitRecordEditing(RecordHome *home) {
  SizePromptToText((u8 *)home, home->windowFrame,
                  GetMessageString(gMessageBank, RECORD_HOME_MSG_QUIT_EDITING), HOME_PROMPT_FIRST_TILE, 1,
                  HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  MemberCallbackRecord onYes;
  onYes = gRecordHomeHandlers[HOME_HANDLER_ASK_SAVE_28];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)home, 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
