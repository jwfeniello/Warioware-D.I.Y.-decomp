#include "wwdiy/multiplayer_calls.h"
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" int AreOwnedChannelEntriesReady(MpSRMgr *, MpSendHandle *);
extern "C" int HasAvailableChannelEntries(MpSRMgr *, MpSendHandle *);
extern "C" int ClaimChannelEntries(MpSRMgr *, MpSendHandle *);
extern "C" u32 GetMpDestMask(MpSRMgr *, int destMask, int doneMask);
extern "C" void StartMpHandle(MpSendHandle *);

#pragma always_inline on
/* The managers' own record channels, not a user's port. */
static inline bool IsRecordPort(u32 port) {
    return port == MP_PORT_RECORDS || port == MP_PORT_RECORDS_8_TO_10;
}

static inline bool HaveSamePort(const MpSendHandle *a, const MpSendHandle *b) { return a->port == b->port; }

/* Whether an earlier sender uses the same port to one of the same systems. */
static inline int IsPortTaken(MpSRMgr *manager, MpSendHandle *sender, int index) {
    int taken = 0;
    for (int i = 0; i < index; i++) {
        if (manager->senders[i] != 0 && HaveSamePort(manager->senders[i], sender)) {
            u32 mask = GetMpDestMask(manager, sender->destMask, sender->base.doneMask);
            u32 otherMask = GetMpDestMask(manager, manager->senders[i]->destMask, manager->senders[i]->base.doneMask);
            if (mask & otherMask) {
                taken = 1;
                break;
            }
        }
    }
    return taken;
}

/* Chooses the sender whose packet goes out next, 0 for none. A sender is a
 * candidate if it has data and its window is not full; a record sender is
 * one at once, a user's sender needs receivers that are open on the other
 * side (it claims them when it starts) and no other sender on the same port
 * to the same system before it. Of the candidates with the lowest `aid`
 * field (here probably a priority) the one that is due first is taken, and
 * the waiting of the others counts on. */
extern "C" MpSendHandle *SelectMpSender(MpSRMgr *manager) {
    int i;
    MpSendHandle *chosen;
    MpSendHandle *sender;
    u32 lowest;
    int found;
    int foundDue;

    for (;;) {
        chosen = 0;
        lowest = 0;
        found = 0;
        u32 shortest = 0;
        u8 ready[MP_MAX_HANDLES];
        for (int index = 0; index < MP_MAX_HANDLES; index++) {
            sender = manager->senders[index];
            ready[index] = 0;
            if (sender != 0 && MP_VIRTUALS(sender)->hasDataToSend() && sender->base.packetIndex < sender->base.windowSize) {
                if (IsRecordPort(sender->port)) {
                    ready[index] = 1;
                } else if (sender->base.state == MP_HANDLE_ACTIVE) {
                    if (AreOwnedChannelEntriesReady(manager, sender))
                        ready[index] = 1;
                } else if (manager->peerStateSent == 0) {
                    ready[index] = 0;
                } else if (!IsPortTaken(manager, sender, index) && HasAvailableChannelEntries(manager, sender)) {
                    ready[index] = 1;
                }
            }
        }

        for (int i = 0; i < MP_MAX_HANDLES; i++) {
            sender = manager->senders[i];
            if (ready[i] && (!found || sender->aid < lowest)) {
                lowest = sender->aid;
                found = 1;
            }
        }
        if (!found)
            return 0;

        foundDue = 0;
        for (i = 0; i < MP_MAX_HANDLES; i++) {
            sender = manager->senders[i];
            if (ready[i] && lowest == sender->aid) {
                if (!foundDue || sender->interval - sender->waited < shortest) {
                    shortest = sender->interval - sender->waited;
                    foundDue = 1;
                    chosen = sender;
                }
            }
        }

        if (chosen->base.state != MP_HANDLE_ACTIVE) {
            StartMpHandle(chosen);
            if (!IsRecordPort(chosen->port)) {
                if (!ClaimChannelEntries(manager, chosen))
                    MpAssertFailed(0x105f);
                continue;              /* it may not be ready yet: choose again */
            }
        }

        if (shortest != 0) {
            for (i = 0; i < MP_MAX_HANDLES; i++) {
                sender = manager->senders[i];
                if (ready[i] && lowest == sender->aid) {
                    sender->waited += shortest;
                    if (sender->interval < sender->waited)
                        sender->waited = sender->interval;
                }
            }
        }
        chosen->waited = 0;
        return chosen;
    }
}
