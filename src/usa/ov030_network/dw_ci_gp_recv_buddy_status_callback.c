#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/ov030_network.h"

typedef struct GpStatusNotice {
    s32 profileId;
    u32 date;
    s32 index;                 /* in GameSpy's buddy list */
} GpStatusNotice;

extern FriendState gFriendState;
s32 gpGetBuddyStatus(void *, s32, GpBuddyStatus *);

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
