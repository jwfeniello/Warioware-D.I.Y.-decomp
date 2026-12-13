/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RegisterPendingChannelItem main_02019c64_usa_RegisterPendingChannelItem
#define MpAssertFailed target_0201856c
#define SetMpHandleRegistered target_02018774
#define StartMpHandle target_020187e4
#define GetActiveChannelMask_0201996c target_0201996c
#define QueueOpenChannelRecord target_0201bbc4
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void MpAssertFailed(int line);
/* AIDs of the connected peers; without includeSelf, not the local AID */
unsigned GetActiveChannelMask_0201996c(MpSRMgr *, int includeSelf);
void SetMpHandleRegistered(MpRecvHandle *, int registered);
void StartMpHandle(MpRecvHandle *);
void QueueOpenChannelRecord(MpSRMgr *, MpRecvHandle *);
}

/* Registers a receiver in the manager's receiver list, like
 * RegisterChannelItem for senders. If its peer is not connected (its bit
 * in doneMask) the receiver only passes through REGISTERED and ACTIVE and
 * is unregistered again (ending FAILED). Otherwise an OPEN record announces
 * it to the peer, it becomes ACTIVE and is listed. Returns 0 if it was
 * already listed, else 1. */
extern "C" int RegisterPendingChannelItem(MpSRMgr *manager, MpRecvHandle *receiver) {
  if (!receiver)
    MpAssertFailed(1448);
  if (receiver->base.state)
    MpAssertFailed(1449);
  if (receiver->port > MP_MAX_USER_PORT)
    MpAssertFailed(1452);
  for (int i = 0; i < MP_MAX_HANDLES; ++i)
    if (manager->receivers[i] == receiver)
      return 0;
  {
    /* pack the list */
    int i = 0;
    for (;;) {
      for (; i < MP_MAX_HANDLES; ++i) {
        if (!manager->receivers[i])
          break;
      }
      int j;
      for (j = i + 1; j < MP_MAX_HANDLES; ++j) {
        if (manager->receivers[j]) {
          manager->receivers[i] = manager->receivers[j];
          manager->receivers[j] = 0;
          break;
        }
      }
      if (j >= MP_MAX_HANDLES)
        break;
    }
  }
  receiver->base.doneMask |= ~GetActiveChannelMask_0201996c(manager, 0);
  for (int i = 0; i < MP_MAX_HANDLES; ++i)
    if (!manager->receivers[i]) {
      if (receiver->base.doneMask & (1u << receiver->aid)) {
        SetMpHandleRegistered(receiver, 1);
        StartMpHandle(receiver);
        SetMpHandleRegistered(receiver, 0);
      } else {
        QueueOpenChannelRecord(manager, receiver);
        SetMpHandleRegistered(receiver, 1);
        StartMpHandle(receiver);
        manager->receivers[i] = receiver;
      }
      return 1;
    }
  MpAssertFailed(1524);
  return 0;
}
