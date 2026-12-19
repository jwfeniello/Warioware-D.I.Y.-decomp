/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckReceiveStopped ov005_021fffd8_usa_m2c
#define CheckSendStopped ov005_021fffb4_usa_m2c
#define CheckProductKind ov005_0220139c_usa_m2c
#define CheckPartnerFriendResult ov005_02201498_usa_m2c
#define HasSendStopped target_021ff828
#define HasReceiveStopped target_021ff850
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern unsigned char *gCenterWork;
int HasSendStopped();
int HasReceiveStopped();

/* Whether receiving from the partner has stopped; the link then counts as
 * failed. */
int CheckReceiveStopped(CenterScene *scene) {
    if (HasReceiveStopped() != 0) {
        scene->linkFailed = 1;
        return 1;
    }
    return 0;
}

/* The same for sending. */
int CheckSendStopped(CenterScene *scene) {
    if (HasSendStopped() != 0) {
        scene->linkFailed = 1;
        return 1;
    }
    return 0;
}

/* Checks the kind of product (0-2) the partner sent. */
int CheckProductKind(CenterScene *scene) {
    if ((unsigned int) scene->productKind >= SAVE_KINDS) {
        scene->linkFailed = 1;
        return 0;
    }
    return 1;
}

/* Checks the partner's result of registering wirelessly: done, or already
 * registered. */
int CheckPartnerFriendResult(CenterScene *scene) {
    int result;

    result = CENTER_WIFI->partnerFriendResult;
    if ((result != TRANSFER_FRIEND_DONE) && (result != TRANSFER_FRIEND_KNOWN)) {
        scene->linkFailed = 1;
        return 0;
    }
    return 1;
}
