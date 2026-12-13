/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseAllChannelSlots main_02019bd4_usa_ghidra
#define UnregisterMpSender target_0201c6ac
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern void UnregisterMpSender();

/* Removes every sender from the manager's sender list except the
 * manager's own two record senders. */
void ReleaseAllChannelSlots(MpSRMgr *manager)

{
  MpSendHandle *sender;
  unsigned index;
  
  index = 0;
  do {
    sender = manager->senders[index];
    if ((sender != 0 && sender != &manager->recordSender.send) &&
        sender != &manager->recordSender14.send) {
      UnregisterMpSender(manager,index,0);
    }
    index = index + 1;
  } while (index < MP_MAX_HANDLES);
  return;
}
