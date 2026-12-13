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

/* The Save button (COMIC_CB_ASK_SAVE, proposed AskSaveComic): asks "Save?";
 * yes opens the saving window (COMIC_CB_SAVE), and when its animation ends
 * the comic is marked saved (COMIC_CB_SAVED). */
extern "C" void ov014_021dfdd8_usa_SetupPanelState(ComicHome *home, MenuSprite *button) {
  ActivateButtonAndPlaySound(SCENE(home), SCENE(button), 0, 1, 0);
  {
    MemberCallbackRecord saved = gComicHomeCallbacks[COMIC_CB_SAVED];
    saved.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&home->savingWindow.sprite.done = saved;
  }
  SizePromptToText(SCENE(home), home->windowFrame,
                  GetMessageString(gMessageBank, COMIC_MSG_SAVE), COMIC_PROMPT_ARGS);
  MemberCallbackRecord onYes;
  onYes = gComicHomeCallbacks[COMIC_CB_SAVE];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(SCENE(home), 0, onYes, gNoCallback, gNoCallback,
                  gNoCallback, gNoCallback);
}
