/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMpSRMgr main_0201988c_usa_m2c_sweep_sp2p4_byte
#define DeleteMpSRMgr main_020198f8_usa_m2c_sweep_sp2p4_byte
#define __cxa_vec_cleanup target_020b6020
#define DestructMpSysRecvHandle target_02019878
#define DestructMpSRHandleBase target_02018698
#define OperatorDelete_02002878 target_02002878
#define ResetChannelManagerSlots target_02019f64
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

void OperatorDelete_02002878(void *memory);
void __cxa_vec_cleanup(void *array, int count, int size, void *destruct);
MpSRHandle *DestructMpSysRecvHandle(MpSRHandle *handle); /* CSysRecvHandle's destructor */
extern void *target_020c09b8[];
#define gMpSRMgrVtable target_020c09b8

/* CMpSRMgr's destructor. Older version, not used by the build: the current
 * source is mw_calls_typed_main_usa_300_1_arm.c. */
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
