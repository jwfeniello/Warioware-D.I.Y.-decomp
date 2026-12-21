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
