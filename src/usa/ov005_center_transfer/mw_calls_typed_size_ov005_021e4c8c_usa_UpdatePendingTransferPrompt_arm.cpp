/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWiiSearch ov005_021e4c8c_usa_UpdatePendingTransferPrompt
#define OpenLink target_021ff3b8
#define WatchLink target_021fff34
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kResumeConnectMenu gCenterSteps2[51]  /* 021e506c */
#define kConnectToWii gCenterSteps2[50]  /* 021e4d00 */
extern "C" void OpenLink(CenterScene *);

/* Step: makes the link ready and starts looking for a Wii. A lost link
 * brings the first menu back. */
extern "C" void StartWiiSearch(CenterScene *scene) {
  OpenLink(scene);
  if (scene->link->connected) {
    WatchLink(scene, 1, 0, kResumeConnectMenu);
    scene->requestStep = kConnectToWii;
  }
}
