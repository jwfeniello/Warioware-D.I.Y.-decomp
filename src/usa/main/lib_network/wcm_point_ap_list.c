/* WCM: the list of access points found. */
#include "wwdiy/net_stack.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern WcmWork *WCMi_GetSystemWork();
extern WcmAccessPoint *WcmSearchIndexedApList();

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
