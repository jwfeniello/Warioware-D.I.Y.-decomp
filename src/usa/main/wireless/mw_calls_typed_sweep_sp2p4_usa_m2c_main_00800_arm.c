/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMpDestMask main_0201c684_usa_m2c_sweep_sp2p4_volatile
#define DestructMpScanBuffers main_0201d6b4_usa_m2c_sweep_sp2p4_byte
#define DestructMpMgr main_0201d6cc_usa_m2c_sweep_sp2p4_byte
#define DeleteMpMgr main_0201d70c_usa_m2c_sweep_sp2p4_byte
#define DestructMpParentParam target_0201d68c
#define OperatorDelete_02002878 target_02002878
#define DestructMpScanParam target_0201d6b0
#define ShutDownMpSession target_0201db08
#define DestructMpSRMgr target_0201988c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

void OperatorDelete_02002878(void *memory);
void DestructMpParentParam(void *parentParamSpace);
void DestructMpScanParam(void *scanParamSpace);
void *target_0201d6b4(unsigned char *scanBuffers);  /* DestructMpScanBuffers, below */
extern void *target_020c09d8[];
#define gMpMgrVtable target_020c09d8

/* The AIDs a packet really goes to, of the ones in `destMask`: a parent
 * leaves out itself and the ones that are done, a child can only send to
 * its parent. (myAid is read as volatile: a plain read compiles
 * differently.) */
int GetMpDestMask(const volatile MpSRMgr *manager, int destMask, int doneMask)
{
    int isParent;

    if (manager->myAid == MP_PARENT_AID) {
        isParent = 1;
    } else {
        isParent = 0;
    }
    if (isParent != 0) {
        doneMask |= 1 << MP_PARENT_AID;
    } else {
        destMask = 1 << MP_PARENT_AID;
    }
    return destMask & ~doneMask;
}

/* The destructor of the session's scan buffers (MpMgr.scanBufferSpace up to
 * scanParam): destroys the room for the scan parameters in it, which is
 * empty work. */
void *DestructMpScanBuffers(unsigned char *scanBuffers)
{
    DestructMpScanParam(scanBuffers + 0xE4);
    return scanBuffers;
}

/* CMpMgr's destructor: ends the session first, whatever it was doing. */
MpMgr *DestructMpMgr(MpMgr *session)
{
    session->vtable = gMpMgrVtable;
    ShutDownMpSession(session);
    target_0201d6b4(session->scanBufferSpace);
    DestructMpParentParam(session->parentParamBuffer);
    DestructMpSRMgr(&session->sr);
    return session;
}

/* CMpMgr's deleting destructor. */
MpMgr *DeleteMpMgr(MpMgr *session)
{
    session->vtable = gMpMgrVtable;
    ShutDownMpSession(session);
    target_0201d6b4(session->scanBufferSpace);
    DestructMpParentParam(session->parentParamBuffer);
    DestructMpSRMgr(&session->sr);
    OperatorDelete_02002878(session);
    return session;
}
