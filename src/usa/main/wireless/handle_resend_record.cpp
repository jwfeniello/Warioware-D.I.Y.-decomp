#include "wwdiy/multiplayer.h"
#include "wwdiy/decls/main_wireless.h"
extern "C" {
MpSysSendHandle *GetMpRecordSender(MpSRMgr *, unsigned);
int IsMpSenderListed(MpSRMgr *, MpSysSendHandle *);
void RewindMpSendHandle(MpSendHandle *, unsigned);
}

/* Handles an MP_RECORD_8 from `aid`: the receiver with `tag` on `port`
 * skipped a packet, so the sender serving it rewinds to `packet`. On the
 * record ports the sender is the manager's own record sender and the tag
 * is its record sequence number; the port-14 sender is never asked
 * (assertion). Otherwise the sender is found through the remote port the
 * receiver opened. */
extern "C" void HandleResendRecord(MpSRMgr *manager, unsigned aid,
                                        unsigned tag, unsigned port,
                                        unsigned packet) {
  if (port == MP_PORT_RECORDS)
    goto record_port;
  if (port != MP_PORT_RECORDS_8_TO_10)
    goto user_port;
record_port:
  {
    MpSysSendHandle *sender = GetMpRecordSender(manager, port);
    if (sender == &manager->recordSender14)
      MpAssertFailed(3964);
    if (!IsMpSenderListed(manager, sender) || tag != sender->sequence)
      return;
    RewindMpSendHandle(&sender->send, packet);
    return;
  }
user_port:
  for (unsigned i = 0; i < manager->remotePortCount; ++i) {
    MpRemotePort *remote = &manager->remotePorts[i];
    if (remote->aid == aid && remote->tag == tag) {
      if (remote->port != port)
        MpAssertFailed(3982);
      if (remote->owner)
        RewindMpSendHandle(remote->owner, packet);
      return;
    }
  }
}
