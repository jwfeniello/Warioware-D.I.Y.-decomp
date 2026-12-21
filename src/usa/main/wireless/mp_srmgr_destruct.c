#include "wwdiy/multiplayer_calls.h"

void OperatorDelete_02002878(void *memory);
void __cxa_vec_cleanup(void *array, int count, int size, void *destruct);
MpSRHandle *DestructMpSysRecvHandle(MpSRHandle *handle); /* CSysRecvHandle's destructor */
extern void *target_020c09b8[];
#define gMpSRMgrVtable target_020c09b8

/* CMpSRMgr's destructor. Older version, not used by the build: the current
 * source is src/usa/main/wireless/destruct_mp_sr_mgr.c. */
MpSRMgr *DestructMpSRMgr(MpSRMgr *manager)
{
    manager->vtable = gMpSRMgrVtable;
    ResetChannelManagerSlots(manager);
    __cxa_vec_cleanup(manager->recordReceivers14, MP_MAX_PEERS, sizeof(MpSysRecvHandle),
                 DestructMpSysRecvHandle);
    __cxa_vec_cleanup(manager->recordReceivers, MP_MAX_PEERS, sizeof(MpSysRecvHandle),
                 DestructMpSysRecvHandle);
    DestructMpSRHandleBase(&manager->recordSender14.send.base);
    DestructMpSRHandleBase(&manager->recordSender.send.base);
    return manager;
}

/* CMpSRMgr's deleting destructor. */
MpSRMgr *DeleteMpSRMgr(MpSRMgr *manager)
{
    manager->vtable = gMpSRMgrVtable;
    ResetChannelManagerSlots(manager);
    __cxa_vec_cleanup(manager->recordReceivers14, MP_MAX_PEERS, sizeof(MpSysRecvHandle),
                 DestructMpSysRecvHandle);
    __cxa_vec_cleanup(manager->recordReceivers, MP_MAX_PEERS, sizeof(MpSysRecvHandle),
                 DestructMpSysRecvHandle);
    DestructMpSRHandleBase(&manager->recordSender14.send.base);
    DestructMpSRHandleBase(&manager->recordSender.send.base);
    OperatorDelete_02002878(manager);
    return manager;
}
