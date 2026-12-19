/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFriendCrate ov005_021ece70_usa_CopyTransferSlotRecords
#define gNoCallback target_020bfc00
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterStepOpenCratePage;
extern CenterWork *gCenterWork;
extern int gCenterFriendRow, gCenterFriendPage;
extern u8 *gCenterCrateHeaders;
void StartCenterFadeOut(CenterScene *, SceneCallback done, int fast, int top, int bottom),
    SetCenterStep(CenterScene *, int, SceneCallback);
void MI_CpuCopy8(void *, void *, int);
}

/* OK on the friends' page: copies the chosen friend's crate (records and
 * headers) to the open crate and opens it with a fade. */
extern "C" void OpenFriendCrate(CenterScene *scene) {
    for (int kind = 0; kind < CENTER_CRATE_KINDS; kind++) {
        for (int slot = 0; slot < CENTER_CRATE_SLOTS; slot++) {
            int who = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
            CenterCrateSlot *from = &gCenterWork->crates.slots[who][kind][slot];
            CenterCrateSlot *to = &gCenterWork->friendSlots[kind][slot];
            to->exists = from->exists;
            to->recordId = from->recordId;
            to->filled = from->filled;
            to->createTime = from->createTime;
            to->fileId = from->fileId;
            to->fileSize = from->fileSize;
            to->downloads = from->downloads;
            who = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
            MI_CpuCopy8(gCenterWork->crates.headers[who][kind][slot],
                       gCenterCrateHeaders + kind * (CENTER_CRATE_SLOTS * SAVE_HEADER_SIZE) +
                           slot * SAVE_HEADER_SIZE,
                       SAVE_HEADER_SIZE);
        }
    }
    StartCenterFadeOut(scene, gCenterStepOpenCratePage, 1, 0, 1);
    SetCenterStep(scene, 0, gNoCallback);
}
