#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern CenterWork *gCenterWork;
int AreHandlesDone(CenterScene *, int, int, int);
int CheckPartnerFriendResult(CenterScene *);
void SendToPartner(CenterScene *, int, void *, int);
void ReceiveFromPartner(CenterScene *, int, void *, int);

/* Registering wirelessly: once the exchange tokens have crossed, exchanges the
 * players' friend records. */
void SendFriendRecord(CenterScene *scene) {
    if (AreHandlesDone(scene, 0, 1, 1) == 0) {
        return;
    }
    SendToPartner(scene, CENTER_PORT_DATA, &CENTER_WIFI->ownFriend, sizeof(TransferFriend));
    ReceiveFromPartner(scene, CENTER_PORT_DATA, &CENTER_WIFI->partnerFriend, sizeof(TransferFriend));
    scene->requestStep = gCenterSteps[313] /* CheckNewFriend */;
}

/* Registering wirelessly, last step: both systems know each other's result.
 * With a good one the step ends, and RegisterPartner runs when the window has
 * closed. With a bad one it stays here: the link was marked as failed, which
 * closes the window with an error. */
void FinishFriendExchange(CenterScene *scene) {
    if (AreHandlesDone(scene, 0, 1, 1) == 0) {
        return;
    }
    if (CheckPartnerFriendResult(scene) == 0) {
        scene->requestStep = gCenterSteps[55] /* DoNothing_021e552c */;
        return;
    }
    scene->requestStep = gNoCallback;
}
