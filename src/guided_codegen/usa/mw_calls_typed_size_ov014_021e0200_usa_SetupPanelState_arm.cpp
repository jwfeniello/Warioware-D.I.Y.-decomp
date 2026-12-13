/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskSaveComicBeforeQuit ov014_021e0200_usa_SetupPanelState
#define gNoCallback target_020bfc00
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

/* Quitting with changes (COMIC_CB_ASK_SAVE_BEFORE_QUIT, proposed
 * AskSaveBeforeQuit): asks "Save?"; yes opens the saving window
 * (COMIC_CB_SAVE_BEFORE_QUIT), after whose animation the screen leaves
 * (COMIC_CB_SAVED_LEAVE); no warns that the changes are lost
 * (COMIC_CB_WARN_CHANGES_LOST). */
extern "C" void AskSaveComicBeforeQuit(ComicHome *home) {
  {
    MemberCallbackRecord saved = gComicHomeCallbacks[COMIC_CB_SAVED_LEAVE];
    saved.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->savingWindow.sprite.done = saved;
  }
  SizePromptToText(SCENE(home), home->windowFrame,
                  GetMessageString(gMessageBank, COMIC_MSG_SAVE), COMIC_PROMPT_ARGS);
  MemberCallbackRecord onYes, onNo;
  onNo = gComicHomeCallbacks[COMIC_CB_WARN_CHANGES_LOST];
  onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onYes = gComicHomeCallbacks[COMIC_CB_SAVE_BEFORE_QUIT];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(SCENE(home), 0, onYes, onNo, gNoCallback, gNoCallback,
                  gNoCallback);
}
