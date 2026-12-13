/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gNoCallback target_020bfc00
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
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
extern "C" {
void FillTilemapRange(BgLayer *, unsigned short);
void SetControlVisibility(SceneList *, int);
}

/* After the OK's animation (COMIC_CB_ASK_IMPORT, proposed
 * AskImportComicPanel): unlocks the scene's control, clears main BG0,
 * hides the picker and asks "Import this panel?"; yes imports it
 * (COMIC_CB_IMPORT), no opens the picker again
 * (COMIC_CB_OPEN_IMPORT_PICKER). */
extern "C" void ov014_021e0da4_usa_UpdateSceneControls(ComicHome *home) {
  home->base.control.flags = (home->base.control.flags & ~SCENE_CONTROL_LOCKED);
  FillTilemapRange(gBgLayers, 0);
  SetControlVisibility(&home->importList, 0);
  int message = GetMessageString(gMessageBank, COMIC_MSG_IMPORT_PANEL);
  SizePromptToText(SCENE(home), home->windowFrame, message, COMIC_PROMPT_ARGS);
  MemberCallbackRecord onYes, onNo;
  onNo = gComicHomeCallbacks[COMIC_CB_OPEN_IMPORT_PICKER];
  onNo.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  onYes = gComicHomeCallbacks[COMIC_CB_IMPORT];
  onYes.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(SCENE(home), 0, onYes, onNo, gNoCallback,
                  gNoCallback, gNoCallback);
}
