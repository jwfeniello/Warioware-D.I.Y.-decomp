/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMpSender main_0201c9d4_usa_SelectNextItem
#define GetMpDestMask target_0201c684
#define AreOwnedChannelEntriesReady target_0201b250
#define HasAvailableChannelEntries target_0201b138
#define ClaimChannelEntries target_0201b1b0
#define StartMpHandle target_020187e4
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" int AreOwnedChannelEntriesReady(MpSRMgr *, MpSendHandle *);
extern "C" int HasAvailableChannelEntries(MpSRMgr *, MpSendHandle *);
extern "C" int ClaimChannelEntries(MpSRMgr *, MpSendHandle *);
extern "C" u32 GetMpDestMask(MpSRMgr *, int destMask, int doneMask);
/* Takes one argument; the others are what the registers still hold. */
extern "C" void StartMpHandle(MpSendHandle *, int, int, MpSendHandle *);

/* manager->senders, through its offset: the plain form compiles
 * differently. */
#define SENDERS(manager) ((MpSendHandle **)((u8 *)(manager) + 0x15E0))
MP_FIELD(MpSRMgr, senders, 0x15E0);
#define IS_RECORD_PORT(port) ((port) == MP_PORT_RECORDS || (port) == MP_PORT_RECORDS_8_TO_10)
/* MpSendHandle.field30 and the word at 0x38: how often a sender gets a turn
 * and how much of that it has waited (probably). */
#define SENDER_WAITED(sender) (*(u32 *)(sender)->pad38)

/* Chooses the sender whose packet goes out next, 0 for none. A sender is a
 * candidate if it has data and its window is not full; a record sender is
 * one at once, a user's sender needs receivers that are open on the other
 * side (it claims them when it starts) and no other sender on the same port
 * to the same system before it. Of the candidates with the lowest `aid`
 * field (here probably a priority) the one that is due first is taken, and
 * the waiting of the others counts on. */
extern "C" MpSendHandle *SelectMpSender(MpSRMgr *manager)
{
    for (;;) {
        u8 ready[MP_MAX_HANDLES];
        MpSendHandle *chosen = 0;
        u32 lowest = 0, shortest = 0;
        int found = 0, foundDue;
        int i, j;
        for (i = 0; i < MP_MAX_HANDLES; i++) {
            MpSendHandle *sender = SENDERS(manager)[i];
            ready[i] = 0;
            if (sender == 0) continue;
            if (!sender->base.vtable->hasDataToSend(sender)) continue;
            if (sender->base.packetIndex >= sender->base.windowSize) continue;
            if (IS_RECORD_PORT(sender->port)) { ready[i] = 1; continue; }
            if (sender->base.state == MP_HANDLE_ACTIVE) {
                if (AreOwnedChannelEntriesReady(manager, sender)) ready[i] = 1;
                continue;
            }
            if (manager->peerStateSent == 0) { ready[i] = 0; continue; }
            int conflict = 0;
            for (j = 0; j < i; j++) {
                MpSendHandle *other = SENDERS(manager)[j];
                if (other != 0 && other->port == sender->port) {
                    u32 mask = GetMpDestMask(manager, sender->destMask, sender->base.doneMask);
                    other = SENDERS(manager)[j];
                    u32 otherMask =
                        GetMpDestMask(manager, other->destMask, other->base.doneMask);
                    if (mask & otherMask) { conflict = 1; break; }
                }
            }
            if (!conflict) {
                if (HasAvailableChannelEntries(manager, sender)) ready[i] = 1;
            }
        }
        for (i = 0; i < MP_MAX_HANDLES; i++) {
            MpSendHandle *sender = SENDERS(manager)[i];
            if (ready[i]) {
                if (!found || sender->aid < lowest) { lowest = sender->aid; found = 1; }
            }
        }
        if (!found) return 0;
        foundDue = 0;
        for (i = 0; i < MP_MAX_HANDLES; i++) {
            MpSendHandle *sender = SENDERS(manager)[i];
            if (ready[i] && lowest == sender->aid) {
                if (!foundDue || sender->field30 - SENDER_WAITED(sender) < shortest) {
                    foundDue = 1; chosen = sender; shortest = sender->field30 - SENDER_WAITED(sender);
                }
            }
        }
        if (chosen->base.state != MP_HANDLE_ACTIVE) {
            StartMpHandle(chosen, 16, 1, SENDERS(manager)[15]);
            if (!IS_RECORD_PORT(chosen->port)) {
                if (!ClaimChannelEntries(manager, chosen)) MpAssertFailed(0x105f);
                continue;
            }
        }
        if (shortest) {
            for (i = 0; i < MP_MAX_HANDLES; i++) {
                MpSendHandle *sender = SENDERS(manager)[i];
                if (ready[i] && lowest == sender->aid) {
                    SENDER_WAITED(sender) += shortest;
                    if (sender->field30 < SENDER_WAITED(sender))
                        SENDER_WAITED(sender) = sender->field30;
                }
            }
        }
        SENDER_WAITED(chosen) = 0;
        return chosen;
    }
}
