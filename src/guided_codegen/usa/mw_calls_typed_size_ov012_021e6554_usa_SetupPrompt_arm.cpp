/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskDiscardMakerChanges ov012_021e6554_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[];
}
/* Prompt text: first BG1 character (SizePromptToText). */
#define PROMPT_TEXT_TILE 0x260

/* Second button of "Save?" when quitting: asks "Any changes you've made
 * won't be saved. Is that OK?"; the first button leaves without saving
 * (MAKER_CB_QUIT_WITHOUT_SAVING), the second asks "Quit editing this
 * game?" again (MAKER_CB_ASK_QUIT). */
extern "C" void AskDiscardMakerChanges(MicrogameMaker *scene) {
  SizePromptToText((u8 *)scene, (u8 *)&scene->promptTiles,
                   GetMessageString(gMessageBank, MAKER_MSG_DISCARD), PROMPT_TEXT_TILE, 1,
                   MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
  MemberCallbackRecord onFirst, onSecond;
  onSecond = gMakerCallbacks[MAKER_CB_ASK_QUIT];
  onSecond.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onFirst = gMakerCallbacks[MAKER_CB_QUIT_WITHOUT_SAVING];
  onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)scene, 0, onFirst, onSecond, gNoCallback, gNoCallback,
                                  gNoCallback);
}
