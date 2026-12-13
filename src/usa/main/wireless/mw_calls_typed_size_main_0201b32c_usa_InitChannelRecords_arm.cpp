/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitChannelRecords main_0201b32c_usa_InitChannelRecords
#define AssertMpHandleBusy target_02018744
#define ResetMpHandle target_020186dc
#define ClearChannelRecord target_0201b554
/* NAMES END */
#include "wwdiy/multiplayer.h"
extern "C" {
void ClearChannelRecord(MpSRMgr *, MpRecord *);
void ResetMpHandle(void *handle);
/* asserts that the handle's busy state (REGISTERED or ACTIVE) is `busy` */
void AssertMpHandleBusy(void *handle, int busy);
}

/* Clears the record queue and sets up the manager's record handles: the
 * two record senders (ports 13 and 14, AID 0, field30 1, all AIDs as
 * destinations) and one record receiver per AID and port. Every handle is
 * reset and must not be busy while its fields are set. */
extern "C" void InitChannelRecords(MpSRMgr *manager) {
  for (int i = 0; i < MP_MAX_RECORDS; ++i) {
    ClearChannelRecord(manager, &manager->records[i]);
    manager->queue[i] = 0;
  }
  manager->queueCount = 0;
  manager->sequence = 1;
  ResetMpHandle(&manager->recordSender);
  AssertMpHandleBusy(&manager->recordSender, 0);
  manager->recordSender.send.port = MP_PORT_RECORDS;
  AssertMpHandleBusy(&manager->recordSender, 0);
  manager->recordSender.send.aid = 0;
  AssertMpHandleBusy(&manager->recordSender, 0);
  manager->recordSender.send.field30 = 1;
  AssertMpHandleBusy(&manager->recordSender, 0);
  manager->recordSender.send.destMask = 255;
  manager->recordSender.manager = manager;
  ResetMpHandle(&manager->recordSender14);
  AssertMpHandleBusy(&manager->recordSender14, 0);
  manager->recordSender14.send.port = MP_PORT_RECORDS_8_TO_10;
  AssertMpHandleBusy(&manager->recordSender14, 0);
  manager->recordSender14.send.aid = 0;
  AssertMpHandleBusy(&manager->recordSender14, 0);
  manager->recordSender14.send.field30 = 1;
  AssertMpHandleBusy(&manager->recordSender14, 0);
  manager->recordSender14.send.destMask = 255;
  manager->recordSender14.manager = manager;
  for (unsigned i = 0; i < MP_MAX_PEERS; ++i) {
    ResetMpHandle(&manager->recordReceivers[i]);
    AssertMpHandleBusy(&manager->recordReceivers[i], 0);
    manager->recordReceivers[i].recv.port = MP_PORT_RECORDS;
    AssertMpHandleBusy(&manager->recordReceivers[i], 0);
    manager->recordReceivers[i].recv.aid = i;
    manager->recordReceivers[i].manager = manager;
    ResetMpHandle(&manager->recordReceivers14[i]);
    AssertMpHandleBusy(&manager->recordReceivers14[i], 0);
    manager->recordReceivers14[i].recv.port = MP_PORT_RECORDS_8_TO_10;
    AssertMpHandleBusy(&manager->recordReceivers14[i], 0);
    manager->recordReceivers14[i].recv.aid = i;
    manager->recordReceivers14[i].manager = manager;
  }
  manager->field1514 = 0;
  manager->field1515 = 0;
  manager->peerStateSent = 0;
  manager->peerBits = 0;
  manager->field151A = 0;
  manager->queueOverflow = 0;
}
