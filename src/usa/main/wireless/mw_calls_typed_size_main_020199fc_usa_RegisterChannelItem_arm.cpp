/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterChannelItem main_020199fc_usa_RegisterChannelItem
#define MpAssertFailed target_0201856c
#define GetActiveChannelMask_0201996c target_0201996c
#define SetMpHandleRegistered target_02018774
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void MpAssertFailed(int line);
/* AIDs of the connected peers; without includeSelf, not the local AID */
unsigned GetActiveChannelMask_0201996c(MpSRMgr *, int includeSelf);
void SetMpHandleRegistered(MpSendHandle *, int registered);
}

/* Registers a sender in the manager's sender list: asserts that it is IDLE
 * and uses a user port (the managers' own record senders excepted).
 * Returns 0 if it is already listed. Otherwise the list is first packed
 * (entries moved down over the gaps), the sender gets a window of 256
 * packets, every peer that is not connected is marked done, and the sender
 * is added at the first free entry and REGISTERED; returns 1. */
extern "C" int RegisterChannelItem(MpSRMgr *manager, MpSendHandle *sender) {
  if (!sender)
    MpAssertFailed(1329);
  if (sender->base.state)
    MpAssertFailed(1330);
  if (sender != &manager->recordSender.send &&
      sender != &manager->recordSender14.send && sender->port > MP_MAX_USER_PORT)
    MpAssertFailed(1333);
  for (int i = 0; i < MP_MAX_HANDLES; ++i)
    if (manager->senders[i] == sender)
      return 0;
  {
    int i = 0;
    for (;;) {
      for (; i < MP_MAX_HANDLES; ++i) {
        if (!manager->senders[i])
          break;
      }
      int j;
      for (j = i + 1; j < MP_MAX_HANDLES; ++j) {
        if (manager->senders[j]) {
          manager->senders[i] = manager->senders[j];
          manager->senders[j] = 0;
          break;
        }
      }
      if (j >= MP_MAX_HANDLES)
        break;
    }
  }
  sender->base.doneMask |= ~GetActiveChannelMask_0201996c(manager, 0);
  for (int i = 0; i < MP_MAX_HANDLES; ++i)
    if (!manager->senders[i]) {
      manager->senders[i] = sender;
      sender->base.windowSize = 256;
      SetMpHandleRegistered(sender, 1);
      return 1;
    }
  MpAssertFailed(1385);
  return 0;
}
