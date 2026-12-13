/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskQuitMaker ov012_021e61e0_usa_SetupPanelState
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern int gEditLock;
extern MemberCallbackRecord gMakerCallbacks[];
}
/* Prompt text: first BG1 character (SizePromptToText). */
#define PROMPT_TEXT_TILE 0x260

/* Opens "Quit editing this game?" ("Quit viewing this game?" under
 * MAKER_EDIT_READ_ONLY); the first button runs MAKER_CB_QUIT_CONFIRMED.
 * Called by the quit button (InitPanelScene) and by the second button of
 * "Any changes you've made won't be saved". */
extern "C" void AskQuitMaker(MicrogameMaker *scene) {
  SizePromptToText(
      (u8 *)scene, (u8 *)&scene->promptTiles,
      GetMessageString(gMessageBank,
                       (gEditLock == MAKER_EDIT_READ_ONLY ? MAKER_MSG_QUIT_VIEWING : MAKER_MSG_QUIT_EDITING)),
      PROMPT_TEXT_TILE, 1, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND, 20);
  MemberCallbackRecord onFirst;
  onFirst = gMakerCallbacks[MAKER_CB_QUIT_CONFIRMED];
  onFirst.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2((u8 *)scene, 0, onFirst, gNoCallback, gNoCallback,
                                  gNoCallback, gNoCallback);
}
