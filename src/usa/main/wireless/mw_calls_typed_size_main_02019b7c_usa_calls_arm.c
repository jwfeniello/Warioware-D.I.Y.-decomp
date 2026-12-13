/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseChannelSlotByPointer main_02019b7c_usa_calls
#define MpAssertFailed target_0201856c_a1
#define UnregisterMpSender target_0201c6ac_a3
/* NAMES END */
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
