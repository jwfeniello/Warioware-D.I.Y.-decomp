/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GPRecvBuddyStatusCallback ov030_02219638_usa_m2c_records_members_sweep_sp2p4_natural
#define gFriendState target_02252a08
#define gpGetBuddyStatus target_0205db20
#define DWCi_GetFriendListIndex target_02219704
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct GpStatusNotice {
    s32 profileId;
    u32 date;
    s32 index;                 /* in GameSpy's buddy list */
} GpStatusNotice;

extern FriendState gFriendState;
s32 gpGetBuddyStatus(void *, s32, GpBuddyStatus *);
s32 DWCi_GetFriendListIndex(s32);

/* A friend's status changed: tells the game, with his place in the list. */
void DWCi_GPRecvBuddyStatusCallback(void *connection, GpStatusNotice *notice) {
    GpBuddyStatus status;
    s32 index;

    if (gFriendState.control->statusCallback == NULL) {
        return;
    }
    index = DWCi_GetFriendListIndex(notice->profileId);
    if (index == -1) {
        return;
    }
    gpGetBuddyStatus(connection, notice->index, &status);
    gFriendState.control->statusCallback(index, (u8) status.status, status.locationString, gFriendState.control->statusParam);
}
