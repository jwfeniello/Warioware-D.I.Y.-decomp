/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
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

/* "Save?" answered no while quitting (COMIC_CB_WARN_CHANGES_LOST, proposed
 * WarnComicChangesLost): asks "Your changes will not be saved. OK?"; yes
 * leaves (COMIC_CB_LEAVE), no asks to quit again (COMIC_CB_ASK_QUIT). */
extern "C" void ov014_021e02fc_usa_SetupPrompt(ComicHome *home) {
  SizePromptToText(SCENE(home), home->windowFrame,
                  GetMessageString(gMessageBank, COMIC_MSG_CHANGES_LOST), COMIC_PROMPT_ARGS);
  MemberCallbackRecord onYes, onNo;
  onNo = gComicHomeCallbacks[COMIC_CB_ASK_QUIT];
  onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onYes = gComicHomeCallbacks[COMIC_CB_LEAVE];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(SCENE(home), 0, onYes, onNo, gNoCallback, gNoCallback,
                  gNoCallback);
}
