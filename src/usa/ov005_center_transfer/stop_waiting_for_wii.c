#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReturnToConnectMenuFromWii gCenterSteps[472]  /* 021e87f8 */

/* The Wii sends nothing: the Wii menu is free again, only its link guard is
 * set. */
void StopWaitingForWii(CenterScene *scene) {
  WatchLink(scene, 1, 1, kReturnToConnectMenuFromWii);
}
