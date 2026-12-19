/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GuardWiiShipShelf ov005_021e9638_usa_table_scans
#define WatchLink target_021fff34
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kStopWiiShipping gCenterSteps[417]  /* 021e966c */

/* "Transmitting..." has closed while shipping: the shelf is free again and
 * its link guarded. */
void GuardWiiShipShelf(CenterScene *scene) {
  WatchLink(scene, 1, 1, kStopWiiShipping);
}
