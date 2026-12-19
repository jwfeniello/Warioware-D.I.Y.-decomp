/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishWiiSearch ov005_021e4fd8_usa_ResetSceneCallbacks
#define IsWiiCatalogPending target_021e4e54
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kShowWiiFound gCenterSteps2[42]  /* 021e50d0 */
extern "C" int IsWiiCatalogPending(CenterScene *);

/* Step: the catalogs are there, so closing the search window goes on with
 * "Found a Wii!". */
extern "C" void FinishWiiSearch(CenterScene *scene) {
  if (!IsWiiCatalogPending(scene)) {
    SceneCallback onClose = kShowWiiFound;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    scene->base.onClose = onClose;
    scene->requestStep = gNoCallback;
  }
}
