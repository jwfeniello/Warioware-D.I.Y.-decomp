/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnRecordDeleteButton ov013_021e0a10_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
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

/* The Delete button: asks "Delete this music?" in the other window frame;
 * yes goes on to HOME_HANDLER_DELETE_CONFIRMED. */
extern "C" void OnRecordDeleteButton(RecordHome *home, RecordHomeSprite *button) {
  ActivateButtonAndPlaySound((u8 *)home, (u8 *)button, 0, 1, 0);
  SizePromptToText((u8 *)home, home->windowFrameAlt,
                  GetMessageString(gMessageBank, RECORD_HOME_MSG_DELETE), HOME_PROMPT_FIRST_TILE, 1,
                  HOME_PROMPT_OPEN_SOUND, HOME_PROMPT_CLOSE_SOUND, HOME_PROMPT_PADDING);
  MemberCallbackRecord onYes;
  onYes = gRecordHomeHandlers[HOME_HANDLER_DELETE_CONFIRMED];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)home, 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
