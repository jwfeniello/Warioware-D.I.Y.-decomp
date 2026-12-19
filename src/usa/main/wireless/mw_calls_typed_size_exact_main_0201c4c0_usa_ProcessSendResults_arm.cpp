/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessSendResults main_0201c4c0_usa_ProcessSendResults
#define IsSendSlotComplete target_020188dc
#define RemoveOwnedChannelEntries target_0201b298
#define ReleaseChannelSlotByPointer target_02019b7c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MpAssertFailed target_0201856c
#define GetChannelEntryForType target_0201b4fc
#define AckMpSendWindow target_0201c868
#define ClearChannelEntry target_0201c3ac
#define ClearAllChannelEntries target_0201c3c8
#define ComputeChannelMask target_0201c684
/* NAMES END */
#include "wwdiy/multiplayer.h"
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" u32 DisableIrq(void);
extern "C" void SetIrqDisableBit(u32 state);
extern "C" void MpAssertFailed(int line);
extern "C" int IsSendSlotComplete(MpSendHandle *sender, u32 packet, u32 failed);
extern "C" MpSysSendHandle *GetChannelEntryForType(MpSRMgr *manager, u32 port);
extern "C" void AckMpSendWindow(MpSRMgr *manager, MpSendHandle *sender, int aidMask, u32 window);
extern "C" void ClearChannelEntry(MpSRMgr *manager, MpSendRequest *request);
extern "C" void ClearAllChannelEntries(MpSRMgr *manager);
extern "C" void RemoveOwnedChannelEntries(MpSRMgr *manager, MpSendHandle *sender, int notify);
extern "C" void ReleaseChannelSlotByPointer(MpSRMgr *manager, MpSendHandle *sender);
extern "C" u32 ComputeChannelMask(MpSRMgr *manager, u32 destMask, u32 doneMask);

/* Holds the interrupt state; the empty constructor and destructor keep
 * the frame layout of the retail code. */
struct ScopeTag {
    int state;

    ScopeTag() {
    }

    ~ScopeTag() {
    }
};

/* Once a frame: hands the results of finished WM sends to their senders
 * and retires finished senders. The done flags are copied with interrupts
 * off. A failed send rewinds its sender (IsSendSlotComplete); when the
 * last packet of a record that needs no window confirmation (record
 * kinds 8-10) went out on a record port, the window counts as confirmed
 * by every AID. Then all requests are cleared, every sender is updated,
 * and senders that are finished (marked succeeded) or have no AID left
 * to serve give up their remote ports and their slot. */
extern "C" void ProcessSendResults(MpSRMgr *manager) {
    u8 done[MP_MAX_SEND_REQUESTS];
    {
        ScopeTag scope;
        u32 s = DisableIrq();
        u32 i;
        for (i = 0; i < MP_MAX_SEND_REQUESTS; i++)
            done[i] = manager->requests[i].done;
        SetIrqDisableBit(s);
    }
    u32 k;
    for (k = 0; k < MP_MAX_SEND_REQUESTS; k++) {
        if (done[k] == 0)
            continue;
        MpSendRequest *request = &manager->requests[k];
        MpSendHandle *sender = request->sender;
        if (sender == 0)
            MpAssertFailed(0xeeb);
        if (sender != 0 && IsSendSlotComplete(sender, request->packet, request->failed) != 0) {
            u32 port = sender->port;
            if (!(port != MP_PORT_RECORDS && port != MP_PORT_RECORDS_8_TO_10)) {
                MpRecord *record = GetChannelEntryForType(manager, port)->record;
                if (record != 0) {
                    u8 kind = record->kind;
                    int ok;
                    switch (kind) {
                    case MP_RECORD_8:
                    case MP_RECORD_9:
                    case MP_RECORD_10:
                        ok = 1;
                        break;
                    default:
                        ok = 0;
                        break;
                    }
                    if (ok)
                        AckMpSendWindow(manager, sender, 0xff, sender->base.window);
                }
            }
        }
        ClearChannelEntry(manager, request);
    }
    ClearAllChannelEntries(manager);
    for (int j = 0; j < MP_MAX_HANDLES; j++) {
        MpSendHandle *o = manager->senders[j];
        if (o == 0)
            continue;
        MP_VIRTUALS(o)->update();
        if (o->base.finished != 0) {
            o->base.succeeded = 1;
            RemoveOwnedChannelEntries(manager, o, 0);
            ReleaseChannelSlotByPointer(manager, o);
        } else if (ComputeChannelMask(manager, o->destMask, o->base.doneMask) == 0) {
            RemoveOwnedChannelEntries(manager, o, 0);
            ReleaseChannelSlotByPointer(manager, o);
        }
    }
}
