/* WCM: the list of access points found. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_PointApList main_02086d84_usa_ghidra
#define OS_RestoreInterrupts target_02094b80
#define WCMi_GetSystemWork target_0208578c
#define WcmSearchIndexedApList target_02086fd0
#define OS_DisableInterrupts target_02094b6c
/* NAMES END */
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
