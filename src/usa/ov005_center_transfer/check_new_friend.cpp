#include "wwdiy/center_exchange.h"
extern "C" {
extern CenterWork *gCenterWork;
extern SceneCallback gCenterSteps[];
extern int gCenterFriendPage, gCenterFriendRow;
int AreHandlesDone(CenterScene *, int, int, int),
    Transfer_FindFriendIndex(unsigned char *worker, TransferFriend *),
    Transfer_AddFriendRecord(unsigned char *worker, TransferFriend *, int, int friendIndex, int probe);
unsigned char *GetTransferHolder();
void SendToPartner(CenterScene *, int, int *, int),
    ReceiveFromPartner(CenterScene *, int, int *, int);
}

/* Registering wirelessly: finds out whether this system can take the partner
 * (already known, or tried without writing), tells the partner the result and
 * waits for the partner's own. */
extern "C" void CheckNewFriend(CenterScene *scene) {
    if (!AreHandlesDone(scene, 0, 1, 1))
        return;
    unsigned char *worker = GetTransferHolder();
    int friendIndex = gCenterFriendRow + gCenterFriendPage * CENTER_FRIEND_PAGE;
    int result = TRANSFER_FRIEND_KNOWN;
    if (Transfer_FindFriendIndex(worker, &CENTER_WIFI->partnerFriend) < 0)
        result = Transfer_AddFriendRecord(worker, &CENTER_WIFI->partnerToken, 0, friendIndex, 1);
    CENTER_WIFI->friendResult = result;
    CENTER_WIFI->partnerFriendResult = 0;
    SendToPartner(scene, CENTER_PORT_DATA, &CENTER_WIFI->friendResult, 4);
    ReceiveFromPartner(scene, CENTER_PORT_DATA, &CENTER_WIFI->partnerFriendResult, 4);
    scene->requestStep = gCenterSteps[311] /* FinishFriendExchange */;
}
