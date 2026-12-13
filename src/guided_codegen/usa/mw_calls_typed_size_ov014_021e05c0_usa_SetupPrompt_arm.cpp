/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
}
/* prompt_positions.h declares the scene and controls of these calls as
 * u8 pointers. */
#define SCENE(home) ((u8 *)(home))

/* The Delete button (COMIC_CB_ASK_DELETE, proposed AskDeleteComicPanel):
 * asks "Delete this panel?" in the delete prompt's frame; yes deletes the
 * chosen panel (COMIC_CB_DELETE). */
extern "C" void ov014_021e05c0_usa_SetupPrompt(ComicHome *home, MenuSprite *button) {
  ActivateButtonAndPlaySound(SCENE(home), SCENE(button), 0, 1, 0);
  SizePromptToText(SCENE(home), home->windowFrameAlt,
                  GetMessageString(gMessageBank, COMIC_MSG_DELETE_PANEL), COMIC_PROMPT_ARGS);
  MemberCallbackRecord onYes;
  onYes = gComicHomeCallbacks[COMIC_CB_DELETE];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(SCENE(home), 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
