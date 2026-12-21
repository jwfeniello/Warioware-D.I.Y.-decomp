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
