/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseLink ov005_021ff514_usa_call
#define StopLinkTransfers ov005_021ff8f0_usa_call
#define ClearLinkError ov005_021ff934_usa_call
#define ClearPartnerGoneError ov005_021ff968_usa_call
#define StopWatchingLink ov005_021fff00_usa_body
#define ClearWifiErrors ov005_022003f0_usa_call
#define IsWifiBusy ov005_022012ec_usa_call
#define HideFooterButtons ov005_0220193c_usa_call
#define SetSelectionMarkShape ov005_022025a8_usa_call
#define HideNote ov005_02202e40_usa_call
#define StopPackThread ov005_02203438_usa_call
#define PackCreation ov005_0220348c_usa_call
#define UnpackCreation ov005_022034c8_usa_call
#define CopyPackedCreation ov005_02203508_usa_call
#define DestructWfcSettingsScene ov005_022036f0_usa_call
#define DeletingDestructWfcSettingsScene ov005_0220370c_usa_call
#define DeletingDestructCenterList ov005_02203730_usa_call
#define gMpMgr target_021a2b34
#define SetSpriteAnimationIndex target_0200aa2c
#define StartPackThread target_02203284
#define gWifiUtilityBaseVtables target_02206450
#define DestructCompositeInPlace target_02002090
#define OperatorDelete_02002878 target_02002878
#define ClearMpError target_0201dc84
#define GetTransferHolder target_020263b8
#define gCenterWork target_021a2b90
#define SeekKeyframeToEnd target_0200d3d8
#define DestructDisplayContainerBase target_02011b80
#define ReleaseChannelSlotByPointer target_02019b7c
#define CloseChannelSlotsForOwner target_02019e10
#define GetMpSRMgr target_0201d91c
#define StopMpSession target_0201dbf8
#define GetMpError target_0201dc78
#define Transfer_DismissError target_02026534
#define Transfer_IsNdRequestPending target_02026704
#define Transfer_HasDownloadFailed target_02026714
#define Transfer_ClearDownloadFailed target_02026724
#define Transfer_IsStorageRequestPending target_020267e0
#define Transfer_HasStorageFailed target_020267f0
#define Transfer_ClearStorageFailed target_02026800
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define OS_WakeupThreadDirect target_020934dc
#define ResetLinkHandles target_021fd420
#define gNoCallback target_020bfc00
#define CanRunStep target_021fc1d8
#define SetFooterButton target_0220185c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/center_calls.h"

extern MpMgr *gMpMgr;
extern CenterWork *gCenterWork;
extern int gWifiUtilityBaseVtables;       /* CWifiUtility's vtables for its base */

void DestructCompositeInPlace(void *object, void *baseVtables);
void OperatorDelete_02002878(void *object);
void SetSpriteAnimationIndex(unsigned char *image, int animation);
void SeekKeyframeToEnd(unsigned char *motion);
void DestructDisplayContainerBase(MenuList *list);
void ReleaseChannelSlotByPointer(MpSRMgr *channel, void *handle);
void CloseChannelSlotsForOwner(MpSRMgr *channel, void *handle);
MpSRMgr *GetMpSRMgr(MpMgr *manager);
void StopMpSession(MpMgr *manager);
int GetMpError(MpMgr *manager);
void ClearMpError(MpMgr *manager, int error);
void *GetTransferHolder(void);
void Transfer_DismissError(void *transfer);
int Transfer_IsNdRequestPending(void *transfer);
int Transfer_HasDownloadFailed(void *transfer);
void Transfer_ClearDownloadFailed(void *transfer);
int Transfer_IsStorageRequestPending(void *transfer);
int Transfer_HasStorageFailed(void *transfer);
void Transfer_ClearStorageFailed(void *transfer);
void WakeThreadIfNotDone(void *thread);
int OS_IsThreadTerminated(void *thread);
void OS_WakeupThreadDirect(void *thread);
void ResetLinkHandles(CenterLink *link);
void target_021ff934(CenterScene *scene);
void StartPackThread(CenterScene *scene);
void target_02203438(CenterScene *scene);

/* ---- The link ------------------------------------------------------------- */

/* Ends the connection to the partner: takes the handles off the channel,
 * winds the session down and forgets an error. The link's guard
 * (GuardLink) goes, too, unless `keepGuard` is set. */
void CloseLink(CenterScene *scene, int keepGuard)
{
    ResetLinkHandles(scene->link);
    StopMpSession(gMpMgr);
    scene->link->connected = 0;
    target_021ff934(scene);
    if (!keepGuard)
        target_021fff00(scene);
}

/* Stops sending and receiving data; commands still go through. */
void StopLinkTransfers(CenterScene *scene)
{
    MpSRMgr *channel = GetMpSRMgr(gMpMgr);

    ReleaseChannelSlotByPointer(channel, &scene->link->dataOut);
    CloseChannelSlotsForOwner(channel, &scene->link->dataIn);
}

/* Forgets that something went wrong with the link. */
void ClearLinkError(CenterScene *scene)
{
    ClearMpError(gMpMgr, MP_ERROR_NONE);
    scene->linkFailed = 0;
    scene->link->badCommand = 0;
}

/* Forgets the error only when it is that the partner ended the session, as
 * it does after a finished exchange. */
void ClearPartnerGoneError(void)
{
    MpMgr *manager = gMpMgr;

    if (GetMpError(gMpMgr) == MP_ERROR_ENDED_BY_PARENT)
        ClearMpError(manager, MP_ERROR_NONE);
}

/* Takes the guard of the link away: a lost partner ends nothing more. */
void StopWatchingLink(CenterScene *scene)
{
    scene->watchesLink = 0;
    scene->watchesLinkInput = 0;
    scene->onLinkLost = gNoCallback;
    scene->linkFailed = 0;
    scene->linkErrorShown = 0;
}

/* ---- Nintendo Wi-Fi Connection --------------------------------------------- */

/* Forgets the errors of the transfer worker: its last request's, the
 * storage service's, the download server's, and the Center's own note of a
 * bad file. */
void ClearWifiErrors(void)
{
    void *transfer = GetTransferHolder();

    Transfer_DismissError(transfer);
    if (Transfer_HasStorageFailed(transfer))
        Transfer_ClearStorageFailed(transfer);
    if (Transfer_HasDownloadFailed(transfer))
        Transfer_ClearDownloadFailed(transfer);
    gCenterWork->failed = 0;
}

/* 1 while a page change or a network request is under way. */
int IsWifiBusy(CenterScene *scene)
{
    void *transfer;

    if (!CanRunStep(scene))
        return 1;
    transfer = GetTransferHolder();
    if (Transfer_IsStorageRequestPending(transfer))
        return 1;
    return Transfer_IsNdRequestPending(transfer);
}

/* ---- Buttons and marks ------------------------------------------------------ */

/* Hides the buttons at the bottom of the touch screen, without sliding. */
void HideFooterButtons(CenterScene *scene)
{
    int i;

    for (i = 0; i < CENTER_BUTTONS; i++)
        SetFooterButton(scene, i, 0, 1);
}

/* Gives the red frames the shape that fits what they go around: shapes 0-7
 * for the cards, lists and crates, 8-10 for the store, 11 and 12 for its
 * sort order window. The animations are those of CenterOB0 and CenterOB1. */
void SetSelectionMarkShape(CenterScene *scene, int shape)
{
    int animation = 0;

    switch (shape) {
    case 0:
        animation = 79;
        break;
    case 1:
        animation = 111;
        break;
    case 2:
        animation = 81;
        break;
    case 3:
        animation = 80;
        break;
    case 4:
        animation = 136;
        break;
    case 5:
        animation = 167;
        break;
    case 6:
        animation = 83;
        break;
    case 7:
        animation = 84;
        break;
    case 8:
        animation = 91;
        break;
    case 9:
        animation = 76;
        break;
    case 10:
        animation = 77;
        break;
    case 11:
        animation = 92;
        break;
    case 12:
        animation = 90;
        break;
    }
    if (shape >= 11 && shape < 13) {
        SetSpriteAnimationIndex(scene->selectionMarks[3].image, animation);
        return;
    }
    if (shape >= 8 && shape < 11) {
        SetSpriteAnimationIndex(scene->selectionMarks[2].image, animation);
        return;
    }
    SetSpriteAnimationIndex(scene->selectionMarks[0].image, animation);
    SetSpriteAnimationIndex(scene->selectionMarks[1].image, animation);
}

/* Takes the note beside the case ("Available until", "#Shipped") off the
 * top screen at once. */
void HideNote(CenterScene *scene)
{
    /* Not through WidgetMotion: its bit field compiles differently. */
    scene->shelfInfoList.motion[8] &= ~MOTION_REVERSE;
    SeekKeyframeToEnd(scene->shelfInfoList.motion);
    SetControlVisibility(&scene->shelfInfoList, 0);
}

/* ---- The pack thread ----------------------------------------------------------
 * A creation is packed, unpacked or copied on a thread of its own
 * (PackThreadMain), which tells the three jobs apart by the sizes:
 * packSize only packs, transferSize only unpacks, both copy. */

/* The thread (an OSThread); wwdiy/center.h does not name it yet. */
#define PACK_THREAD(scene) ((scene)->pad4B1BC)

/* Ends the pack thread, if one was started, and waits for its end. */
void StopPackThread(CenterScene *scene)
{
    if (scene->packThreadStarted) {
        if (!OS_IsThreadTerminated(PACK_THREAD(scene))) {
            OS_WakeupThreadDirect(PACK_THREAD(scene));
            WakeThreadIfNotDone(PACK_THREAD(scene));
        }
        scene->packThreadStarted = 0;
    }
}

/* Packs `size` bytes of a creation into transferBuffer. */
void PackCreation(CenterScene *scene, int creation, int size)
{
    target_02203438(scene);
    scene->packSource = creation;
    scene->packSize = size;
    scene->packOffset = 0;
    scene->packTarget = 0;
    scene->transferSize = 0;
    StartPackThread(scene);
}

/* Unpacks the creation of `size` packed bytes at `offset` in transferBuffer
 * to `target`. */
void UnpackCreation(CenterScene *scene, int target, int size, int offset)
{
    target_02203438(scene);
    scene->packSource = 0;
    scene->packSize = 0;
    scene->packOffset = offset;
    scene->packTarget = target;
    scene->transferSize = size;
    StartPackThread(scene);
}

/* Copies a creation that came unpacked. */
void CopyPackedCreation(CenterScene *scene, int target, int size, int offset)
{
    target_02203438(scene);
    scene->packSource = 0;
    scene->packSize = size;
    scene->packOffset = offset;
    scene->packTarget = target;
    scene->transferSize = size;
    StartPackThread(scene);
}

/* ---- Destructors --------------------------------------------------------------- */

/* Destructor and deleting destructor of scene mode 8, the Nintendo WFC
 * settings (class CWifiUtility, RunWfcSettings): only its base to destroy. */
void *DestructWfcSettingsScene(void *utility)
{
    DestructCompositeInPlace(utility, &gWifiUtilityBaseVtables);
    return utility;
}

void *DeletingDestructWfcSettingsScene(void *utility)
{
    DestructCompositeInPlace(utility, &gWifiUtilityBaseVtables);
    OperatorDelete_02002878(utility);
    return utility;
}

/* Deleting destructor of the Center's widget list. */
MenuList *DeletingDestructCenterList(MenuList *list)
{
    DestructDisplayContainerBase(list);
    OperatorDelete_02002878(list);
    return list;
}
