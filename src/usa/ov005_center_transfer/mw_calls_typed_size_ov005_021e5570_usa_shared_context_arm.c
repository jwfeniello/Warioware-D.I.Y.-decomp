/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteCatalogSwap ov005_021e5570_usa_shared_context
#define gCenterStepOpenBoxChoiceAfterSwap target_02206080
#define SetCenterStep target_021fc004_a2268080218
#define StartCenterFadeOut target_0220276c_a1051944562
#define gSaveManagerHigh target_021cad24
#define CompleteCatalogSwap_bss_021a59e4 target_021a59e4
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepOpenBoxChoiceAfterSwap;
extern void SetCenterStep(CenterScene *scene, int set, SceneCallback step);
extern void StartCenterFadeOut(CenterScene *scene, SceneCallback done, int slow, int top, int touch);
#define kOpenBoxChoiceAfterSwap gCenterStepOpenBoxChoiceAfterSwap  /* 021e55ec */
extern int gSaveManagerHigh;
extern unsigned int CompleteCatalogSwap_bss_021a59e4;       /* SaveRecord.friendConnections of the current save */

/* The catalogs are exchanged: counts it in the save (up to 9999) and fades
 * to the box choice. */
void CompleteCatalogSwap(CenterScene *scene) {
  unsigned int *counter = &CompleteCatalogSwap_bss_021a59e4;
  unsigned int next;
  next = (*counter) + 1;
  (*counter) = next;
  if (next > 9999U) {
    (*counter) = 9999;
  }
  ((signed char *)&gSaveManagerHigh)[0xB08] = 1;
  StartCenterFadeOut(scene, kOpenBoxChoiceAfterSwap, 1U, 1, 1);
  SetCenterStep(scene, 0, gNoCallback);
}
