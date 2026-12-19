/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMpSRMgr main_0201988c_usa_typed
#define __cxa_vec_cleanup target_020b6020
#define DestructMpSysRecvHandle target_02019878
#define DestructMpSRHandleBase target_02018698
#define ResetChannelManagerSlots target_02019f64
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

void __cxa_vec_cleanup(void *array, int count, int size, void *destruct);
MpSRHandle *DestructMpSysRecvHandle(MpSRHandle *handle);    /* CSysRecvHandle's destructor */
extern void *target_020c09b8[];
#define gMpSRMgrVtable target_020c09b8

/* CMpSRMgr's destructor: ends all transfers, frees the buffers, and
 * destroys the manager's own record handles. */
MpSRMgr *DestructMpSRMgr(MpSRMgr *manager)
{
  manager->vtable = gMpSRMgrVtable;
  ResetChannelManagerSlots(manager);
  __cxa_vec_cleanup(manager->recordReceivers14, MP_MAX_PEERS, sizeof(MpSysRecvHandle), DestructMpSysRecvHandle);
  __cxa_vec_cleanup(manager->recordReceivers, MP_MAX_PEERS, sizeof(MpSysRecvHandle), DestructMpSysRecvHandle);
  DestructMpSRHandleBase(&manager->recordSender14.send.base);
  DestructMpSRHandleBase(&manager->recordSender.send.base);
  return manager;
}
