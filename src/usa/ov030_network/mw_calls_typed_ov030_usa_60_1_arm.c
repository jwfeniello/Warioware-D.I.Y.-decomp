/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WDS_EndScan ov030_0220f738_usa_typed
#define WM_EndScan target_0209f4a4
#define gWdsWork target_02252734
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern int WM_EndScan();
extern WdsWork *gWdsWork;

/* Ends the scan; -1 without a callback, 0 when it was begun. */
int WDS_EndScan(void *callback)
{
  int result;

  if ( callback == 0 )
    return -1;
  gWdsWork->state = 2;
  result = WM_EndScan(callback);
  if ( result == 2 )
    return 0;
  return result;
}
