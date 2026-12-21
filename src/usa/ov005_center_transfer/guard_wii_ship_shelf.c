#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kStopWiiShipping gCenterSteps[417]  /* 021e966c */

/* "Transmitting..." has closed while shipping: the shelf is free again and
 * its link guarded. */
void GuardWiiShipShelf(CenterScene *scene) {
  WatchLink(scene, 1, 1, kStopWiiShipping);
}
