#include "wwdiy/multiplayer.h"

extern void MpAssertFailed(int line);
/* removes entry `index` of the sender list */
extern void UnregisterMpSender(MpSRMgr *, unsigned index, int);

/* Removes `sender` from the manager's sender list, if it is listed. */
void  ReleaseChannelSlotByPointer(MpSRMgr *manager, MpSendHandle *sender)
{
  unsigned int i; 

  if ( sender == 0 )
    MpAssertFailed(1394);
  for ( i = 0; i < MP_MAX_HANDLES; ++i )
  {
    if ( manager->senders[i] == sender )
    {
      UnregisterMpSender(manager, i, 0);
      return;
    }
  }
}
