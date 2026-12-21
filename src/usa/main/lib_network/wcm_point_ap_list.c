/* WCM: the list of access points found. */
#include "wwdiy/net_stack.h"

extern WcmWork *WCMi_GetSystemWork();
extern WcmAccessPoint *WcmSearchIndexedApList();
extern int OS_DisableInterrupts();
extern int OS_RestoreInterrupts();

/* Description of access point number `index`, NULL if there is none. */
u8 *WCM_PointApList(int index)
{
  int irq;
  WcmAccessPoint *accessPoint;

  irq = OS_DisableInterrupts();
  if (WCMi_GetSystemWork() == 0) {
    OS_RestoreInterrupts(irq);
    return 0;
  }
  accessPoint = WcmSearchIndexedApList(index);
  if (accessPoint == 0) {
    OS_RestoreInterrupts(irq);
    return 0;
  }
  OS_RestoreInterrupts(irq);
  return accessPoint->description;
}
