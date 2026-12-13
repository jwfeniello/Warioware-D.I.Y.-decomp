/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleWindowDoneRecord main_0201c8e8_usa_UpdateChannelEntryMask
#define AckMpSendWindow target_0201c868
#define GetChannelEntryForType target_0201b4fc
#define IsChannelRegistered target_02019c30
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
MpSysSendHandle *GetChannelEntryForType(MpSRMgr *, unsigned);
int IsChannelRegistered(MpSRMgr *, MpSysSendHandle *);
void MpAssertFailed(int);
void AckMpSendWindow(MpSRMgr *, MpSendHandle *, unsigned, unsigned);
}

/* Handles an MP_RECORD_9 from `aid`: the receiver with `tag` on `port` has
 * all of `window`, so the sender serving it records the AID's
 * confirmation. Senders are found as in UpdateChannelEntryValue: the
 * manager's record sender (tag = record sequence; port 14 is never asked)
 * or the owner of the remote port the receiver opened. */
extern "C" void HandleWindowDoneRecord(MpSRMgr *manager, unsigned aid,
                                       unsigned tag, unsigned window,
                                       unsigned port) {
  if (port == MP_PORT_RECORDS)
    goto record_port;
  if (port != MP_PORT_RECORDS_8_TO_10)
    goto user_port;
record_port:
  {
    MpSysSendHandle *sender = GetChannelEntryForType(manager, port);
    if (sender == &manager->recordSender14)
      MpAssertFailed(4028);
    if (!IsChannelRegistered(manager, sender) || tag != sender->sequence)
      return;
    AckMpSendWindow(manager, &sender->send, 1u << aid, window);
    return;
  }
user_port:
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *remote = &manager->remotePorts[i];
    if (remote->aid == aid && remote->tag == tag) {
      if (remote->owner)
        AckMpSendWindow(manager, remote->owner, 1u << aid, window);
      return;
    }
  }
}
