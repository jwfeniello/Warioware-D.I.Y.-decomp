#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep52RunFriendListPage target_02205140
#define gStep112RunFriendListPage ReturnToFriendList_data_02205320
#define gStep263SendFriendRecord StartFriendExchange_data_022057d8
void CancelPromptWindow();
void MI_CpuCopy8();
void SlideToPage();
void SetCenterStep();
void StartLinkStep();
void SendToPartner();
void ReceiveFromPartner();
void SetFooterButton();
extern SceneCallback gNoCallback;
extern SceneCallback gStep52RunFriendListPage;
extern SceneCallback gStep112RunFriendListPage;
extern SceneCallback gStep263SendFriendRecord;
extern int gMpMgr;
extern CenterWork *gCenterWork;
int IsMpSessionOff();
int GetTransferHolder();
int Transfer_GetPendingFriend();
int Transfer_CopyOwnExchangeToken();
int Transfer_IsFriendRecordUsed();
int CanRunStep();

/* Back from registering wirelessly: returns to the friend roster. */
void LeaveWirelessRegister(CenterScene *scene) {
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, 0);
    SlideToPage(scene, 0, gStep52RunFriendListPage, 0);
}

/* The same, from the Back button of the page (it is animated). */
void BackFromWirelessRegister(CenterScene *scene, int button) {
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, 0);
    SlideToPage(scene, button, gStep52RunFriendListPage, 0);
}

/* Both players agreed to register each other: exchanges the first of two
 * friend records. The worker's own record (Transfer_GetPendingFriend, pendingFriend)
 * goes out as ownToken and the partner's comes in as partnerToken; ownFriend
 * is prepared for the second exchange (Transfer_CopyOwnExchangeToken takes the friend
 * record, the token replaces it when there is no valid one yet). */
void StartFriendExchange(CenterScene *scene) {
    int worker;

    StartLinkStep(scene, gStep263SendFriendRecord);
    worker = GetTransferHolder();
    MI_CpuCopy8(Transfer_GetPendingFriend(), (int) &CENTER_WIFI->ownToken, sizeof(TransferFriend));
    if ((Transfer_CopyOwnExchangeToken(worker, &CENTER_WIFI->ownFriend) == 0) && (Transfer_IsFriendRecordUsed(worker, &CENTER_WIFI->ownFriend) == 0)) {
        MI_CpuCopy8(Transfer_GetPendingFriend(worker), (int) &CENTER_WIFI->ownFriend, sizeof(TransferFriend));
    }
    SendToPartner(scene, CENTER_PORT_DATA, &CENTER_WIFI->ownToken, sizeof(TransferFriend));
    ReceiveFromPartner(scene, CENTER_PORT_DATA, &CENTER_WIFI->partnerToken, sizeof(TransferFriend));
}

/* Step behind "Now disconnecting... Please wait.": closes the window once the
 * wireless hardware is off and a second has passed. */
void CloseWhenLinkOff(CenterScene *scene) {
    if (CanRunStep() == 0) {
        return;
    }
    if (IsMpSessionOff(gMpMgr) == 0) {
        return;
    }
    if (scene->timer < CENTER_WINDOW_FRAMES) {
        return;
    }
    CancelPromptWindow(scene);
    SetCenterStep(scene, 0, gNoCallback);
}

/* The wireless registration is over: returns to the friend roster. */
void ReturnToFriendList(CenterScene *scene) {
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, 0);
    SlideToPage(scene, 0, gStep112RunFriendListPage, 0);
}
