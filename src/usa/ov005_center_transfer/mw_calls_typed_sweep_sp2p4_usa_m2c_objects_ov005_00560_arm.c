/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveWirelessRegister ov005_021f9400_usa_m2c_objects_sweep_sp2p4_args
#define BackFromWirelessRegister ov005_021f9590_usa_m2c_objects_sweep_sp2p4_args
#define StartFriendExchange ov005_021f95d0_usa_m2c_objects_sweep_sp2p4_args
#define CloseWhenLinkOff ov005_021f9cb0_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToFriendList ov005_021f9d10_usa_m2c_objects_sweep_sp2p4_args
#define SlideToPage target_021fbd50
#define SetFooterButton target_0220185c
#define GetInnerField94 target_020265a4
#define MemCopyAsm target_020956d8
#define Transfer_CopyHeader target_020265b0
#define CancelPromptWindow target_020387d4
#define SetCenterStep target_021fc004
#define StartLinkStep target_021fc26c
#define SendToPartner target_021ff5e0
#define ReceiveFromPartner target_021ff694
#define gNoCallback target_020bfc00
#define gMpMgr target_021a2b34
#define IsChannelIdle target_0201dc28
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_IsStatusBit0Set target_020265d0
#define CanRunStep target_021fc1d8
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep52RunFriendListPage target_02205140
#define gStep112RunFriendListPage target_02205320
#define gStep263SendFriendRecord target_022057d8
void CancelPromptWindow();
void MemCopyAsm();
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
int IsChannelIdle();
int GetTransferContext_020263b8();
int GetInnerField94();
int Transfer_CopyHeader();
int Transfer_IsStatusBit0Set();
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
 * friend records. The worker's own record (GetInnerField94, pendingFriend)
 * goes out as ownToken and the partner's comes in as partnerToken; ownFriend
 * is prepared for the second exchange (Transfer_CopyHeader takes the friend
 * record, the token replaces it when there is no valid one yet). */
void StartFriendExchange(CenterScene *scene) {
    int worker;

    StartLinkStep(scene, gStep263SendFriendRecord);
    worker = GetTransferContext_020263b8();
    MemCopyAsm(GetInnerField94(), (int) &CENTER_WIFI->ownToken, sizeof(TransferFriend));
    if ((Transfer_CopyHeader(worker, &CENTER_WIFI->ownFriend) == 0) && (Transfer_IsStatusBit0Set(worker, &CENTER_WIFI->ownFriend) == 0)) {
        MemCopyAsm(GetInnerField94(worker), (int) &CENTER_WIFI->ownFriend, sizeof(TransferFriend));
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
    if (IsChannelIdle(gMpMgr) == 0) {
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
