/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define gSaveManagerHigh target_021cad24
#define AreComicsEqual target_020321e8
#define ShowPromptChoice2 target_02038290
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
}
/* prompt_positions.h declares the scene and controls of these calls as
 * u8 pointers. */
#define SCENE(home) ((u8 *)(home))
extern "C" {
extern int gEditLock, gComicSaved;
extern u8 gSaveManagerHigh[];
int AreComicsEqual(u8 *, int);
}

/* Asks to quit (COMIC_CB_ASK_QUIT, proposed AskQuitComicHome): "Quit
 * viewing comic?" while read-only, else "Quit comic editing?". Yes leaves
 * at once (COMIC_CB_LEAVE_2) while read-only or when the shown comic equals
 * the saved copy (gComicSaved); otherwise it asks to save first
 * (COMIC_CB_ASK_SAVE_BEFORE_QUIT). */
extern "C" void ov014_021e0084_usa_ShowRecordConfirmation(ComicHome *home) {
  int unchanged = 1;
  if (gEditLock != COMIC_EDIT_READ_ONLY &&
      !AreComicsEqual(*(u8 **)(gSaveManagerHigh + SAVE_HIGH_WRITE_RECORD), gComicSaved))
    unchanged = 0;
  int msg = GetMessageString(gMessageBank,
                            gEditLock == COMIC_EDIT_READ_ONLY ? COMIC_MSG_QUIT_VIEWING : COMIC_MSG_QUIT_EDITING);
  SizePromptToText(SCENE(home), home->windowFrame, msg, COMIC_PROMPT_ARGS);
  if (unchanged) {
    MemberCallbackRecord onYes = gComicHomeCallbacks[COMIC_CB_LEAVE_2];
    onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(SCENE(home), 0, onYes, gNoCallback, gNoCallback,
                    gNoCallback, gNoCallback);
  } else {
    MemberCallbackRecord onYes = gComicHomeCallbacks[COMIC_CB_ASK_SAVE_BEFORE_QUIT];
    onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(SCENE(home), 0, onYes, gNoCallback, gNoCallback,
                    gNoCallback, gNoCallback);
  }
}
