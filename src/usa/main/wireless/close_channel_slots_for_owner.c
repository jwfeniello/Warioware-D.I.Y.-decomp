#include "wwdiy/multiplayer.h"

void MemCopyWrapper(int line);
/* removes entry `index` of the receiver list */
void CloseChannelSlot(MpSRMgr *manager, unsigned index);

/* Removes `receiver` from the manager's receiver list (every entry that
 * holds it). */
void CloseChannelSlotsForOwner(MpSRMgr *manager, MpRecvHandle *receiver)
{
  unsigned index;
  if (receiver == 0)
  {
    MemCopyWrapper(1533);
  }
  index = 0;
  do
  {
    if (manager->receivers[index] == receiver)
    {
      CloseChannelSlot(manager, index);
    }
    index += 1;
  }
  while (index < MP_MAX_HANDLES);
}
