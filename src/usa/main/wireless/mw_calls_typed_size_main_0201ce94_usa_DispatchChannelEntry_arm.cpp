/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleWindowReplyRecord main_0201ce94_usa_DispatchChannelEntry
#define AdvanceMpRecvWindow target_0201ce00
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" void AdvanceMpRecvWindow(MpSRMgr *, MpRecvHandle *, int);

/* Handles an MP_RECORD_10 from `aid` for the receiver with `tag` on
 * `port`: passes `window` to AdvanceMpRecvWindow. On the record
 * ports the receiver is the port-13 record receiver of that AID (also for
 * port 14) if its tag matches; otherwise it is the registered
 * receiver with that AID and tag. */
extern "C" void HandleWindowReplyRecord(MpSRMgr *manager, int aid, int tag,
                                     int window, unsigned port) {
  if (port == MP_PORT_RECORDS || (unsigned)port == MP_PORT_RECORDS_8_TO_10) {
    if (manager->recordReceivers[aid].recv.tag != tag)
      return;
    AdvanceMpRecvWindow(manager, &manager->recordReceivers[aid].recv, window);
    return;
  }
  for (unsigned i = 0; i < MP_MAX_HANDLES; ++i) {
    MpRecvHandle *receiver = manager->receivers[i];
    if (receiver && aid == receiver->aid && tag == receiver->tag) {
      AdvanceMpRecvWindow(manager, receiver, window);
      return;
    }
  }
}
