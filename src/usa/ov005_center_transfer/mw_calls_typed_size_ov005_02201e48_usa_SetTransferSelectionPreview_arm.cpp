/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowCase ov005_02201e48_usa_SetTransferSelectionPreview
#define GetStoreCellGame target_021f5b68
#define CancelCaseLoad target_022022b0
#define SlideCaseOut target_02042710
#define JumpObjectMotionToEnd target_0200e360
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern int gCenterCrateKind, gCenterCrateSlot;
extern CenterWork *gCenterWork;
extern SceneCallback gCenterSteps2[];
int GetStoreCellGame(CenterScene *, int cell);    /* the game in a cell of the store's list */
void CancelCaseLoad(CenterScene *), SlideCaseOut(CreationCase *), JumpObjectMotionToEnd(CreationCase *),
    SetControlVisibility(CreationCase *, int);
}

/* Shows or hides the case on the top screen. Showing: `source` (enum
 * CenterCaseSource) says which product, and DrawCase draws it a frame later.
 * Hiding: the case slides out, or is gone at once with `atOnce`. Either way
 * the creation that was being loaded is forgotten. */
extern "C" void ShowCase(CenterScene *scene, int show, int atOnce, int source) {
  if (show) {
    scene->caseSource = source;
    switch (source) {
    case CENTER_CASE_SHELF:
      scene->caseKind = scene->previewKind;
      scene->caseSlot = -1;
      scene->caseHasBody = scene->ownShelf;
      break;
    case CENTER_CASE_CRATE:
      scene->caseKind = gCenterCrateKind;
      scene->caseSlot = gCenterCrateSlot;
      scene->caseHasBody = 0;
      break;
    case CENTER_CASE_CRATE_LOADED:
      scene->caseKind = gCenterCrateKind;
      scene->caseSlot = gCenterCrateSlot;
      scene->caseHasBody = 1;
      break;
    case CENTER_CASE_STORE:
      scene->caseKind = SAVE_KIND_GAME;
      scene->caseSlot =
          GetStoreCellGame(scene, gCenterWork->store.cell);
      scene->caseHasBody = 0;
      break;
    case CENTER_CASE_STORE_LOADED:
      scene->caseKind = SAVE_KIND_GAME;
      scene->caseSlot =
          GetStoreCellGame(scene, gCenterWork->store.cell);
      scene->caseHasBody = 1;
      break;
    }
    CancelCaseLoad(scene);
    scene->casePending = 1;
    scene->caseWait = 0;
  } else {
    CancelCaseLoad(scene);
    SlideCaseOut(&scene->packageCase);
    SceneCallback onOut = CENTER_STEPS2(609) /* OnCaseSlidOut */;
    onOut.adjust -= SCENE_CALLBACK_ADJUST;
    scene->packageCase.onScroll = onOut;
    scene->thumbnailSource = 0;
    if (atOnce) {
      JumpObjectMotionToEnd(&scene->packageCase);
      SetControlVisibility(&scene->packageCase, 0);
    }
  }
}
