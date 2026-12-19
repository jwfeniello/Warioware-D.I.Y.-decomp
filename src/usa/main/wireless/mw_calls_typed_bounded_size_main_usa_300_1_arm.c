/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMpSenderListed main_02019c30_usa_typed_bounded
#define IsMpRecordQueued main_0201b97c_usa_typed_bounded
#define MessagesEqual target_0201b7c4
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Whether a sender is in the manager's list of senders. */
int IsMpSenderListed(MpSRMgr *manager, const MpSendHandle *sender)
{
  unsigned int i;

  for (i = 0; i < MP_MAX_HANDLES; ++i) {
    if (manager->senders[i] == sender)
      return 1;
  }
  return 0;
}

/* Whether a record with the same content already waits to be sent. */
int IsMpRecordQueued(MpSRMgr *manager, const MpRecord *record)
{
  unsigned int i;

  for (i = 0; i < manager->queueCount; ++i) {
    if (MessagesEqual(manager->queue[i], record) != 0)
      return 1;
  }
  return 0;
}
