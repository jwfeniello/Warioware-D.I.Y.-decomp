/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WithdrawSentCommand ov005_021e6cbc_usa_call
#define FinishDeliveryProgress ov005_021e6ec4_usa_body
#define DoNothing_021e770c ov005_021e770c_usa_call
#define WaitForRefusalSent ov005_021e7a28_usa_call
#define DoNothing_021e7e9c ov005_021e7e9c_usa_call
#define KeepStocking ov005_021e8100_usa_call
#define StopListeningForCommand ov005_021e9df4_usa_call
#define ListenForCommand ov005_021e9e20_usa_call
#define WaitForWiiCatalog ov005_021ea0e8_usa_call
#define EnableInterrupts_021ea1ec ov005_021ea1ec_usa_call
#define UnlockWfcMenu ov005_021ea7c8_usa_call
#define ClearStoreStep ov005_021eb4d4_usa_body
#define UnlockWfcMenuB ov005_021eb73c_usa_call
#define gMpMgr target_021a2b34
#define GetMpSRMgr target_0201d91c
#define ResetMpHandle target_020186dc
#define AssertMpHandleBusy target_02018744
#define SetMpRecvBuffer target_02018c48
#define ReleaseChannelSlotByPointer target_02019b7c
#define RegisterPendingChannelItem target_02019c64
#define CloseChannelSlotsForOwner target_02019e10
#define FadeBackToShelf target_021e7a48
#define FinishWiiShipping target_021ea128
#define SetSignalShown target_02201bec
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define AreHandlesDoneB target_021ffa80
#define gNoCallback target_020bfc00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The worker's line while a received product waits to be put on the shelf. */
#define MSG_KEEP_STOCKING 0x1F
/* CenterLink.commandIn and commandOut use this channel port. */
#define CENTER_PORT_REPLY 12
#define REG_IME (*(volatile unsigned short *)0x04000208)

extern MpMgr *gMpMgr;
MpSRMgr *GetMpSRMgr(MpMgr *manager);
void ResetMpHandle(void *handle);
void AssertMpHandleBusy(void *handle, int busy);
void SetMpRecvBuffer(MpSimpleRecvHandle *handle, void *buffer, int size);
void ReleaseChannelSlotByPointer(MpSRMgr *channel, void *handle);
void RegisterPendingChannelItem(MpSRMgr *channel, void *handle);
void CloseChannelSlotsForOwner(MpSRMgr *channel, void *handle);
void FadeBackToShelf(CenterScene *scene);
void FinishWiiShipping(CenterScene *scene);

/* Forgets the command this player sent: takes it off the channel and
 * resets its handle. */
void WithdrawSentCommand(CenterLink *link)
{
    ReleaseChannelSlotByPointer(GetMpSRMgr(gMpMgr), &link->commandOut);
    ResetMpHandle(&link->commandOut);
}

/* The transfer is complete: the carrier on the top screen goes the rest of
 * its way. */
void FinishDeliveryProgress(CenterScene *scene)
{
    scene->deliveryDone = scene->deliveryTotal;
    scene->deliveryArrived = 1;
}

/* An empty step. */
void DoNothing_021e770c(void)
{
}

/* Step after this player refused the partner's request: once the "No" has
 * been sent, back to the shelf. */
void WaitForRefusalSent(CenterScene *scene)
{
    if (scene->link->commandOut.send.base.state == CENTER_LINK_DONE)
        FadeBackToShelf(scene);
}

/* An empty step. */
void DoNothing_021e7e9c(void)
{
}

/* "No" to giving a received product back: the worker asks again to find a
 * place for it. */
void KeepStocking(CenterScene *scene)
{
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(MSG_KEEP_STOCKING)), 0);
}

/* Stops waiting for the partner's next command. */
void StopListeningForCommand(CenterLink *link)
{
    CloseChannelSlotsForOwner(GetMpSRMgr(gMpMgr), &link->commandIn);
    ResetMpHandle(&link->commandIn);
}

/* Waits for a command (one byte) of the partner: player 1 when this DS is
 * the parent, else the parent, player 0. */
void ListenForCommand(CenterLink *link)
{
    MpMgr *manager = gMpMgr;
    MpSRMgr *channel = GetMpSRMgr(gMpMgr);
    int partner;

    ResetMpHandle(&link->commandIn);
    AssertMpHandleBusy(&link->commandIn, 0);
    link->commandIn.recv.port = CENTER_PORT_REPLY;
    partner = manager->parentMode;
    AssertMpHandleBusy(&link->commandIn, 0);
    link->commandIn.recv.aid = partner;
    SetMpRecvBuffer(&link->commandIn, &link->receivedCommand, 1);
    RegisterPendingChannelItem(channel, &link->commandIn);
}

/* Step: the Wii's new catalog is on its way; shows the progress on the top
 * screen and finishes the shipping when it has come. */
void WaitForWiiCatalog(CenterScene *scene)
{
    scene->deliveryDone = scene->link->dataIn.recv.base.progress;
    if (AreHandlesDoneB(scene, 0, 1, 0))
        FinishWiiShipping(scene);
}

/* Enables interrupts and returns whether they were on. */
int EnableInterrupts_021ea1ec(void)
{
    int old = REG_IME;

    REG_IME = 1;
    return old;
}

/* Back on the Nintendo WFC menu from the connection: hides the signal
 * strength and lets the buttons be pressed again. */
void UnlockWfcMenu(CenterScene *scene)
{
    SetSignalShown(scene, 0, 0);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
}

/* Ends the step of the request that runs. */
void ClearStoreStep(CenterScene *scene)
{
    scene->requestStep = gNoCallback;
}

/* The same as 021ea7c8 for another way back to the menu. */
void UnlockWfcMenuB(CenterScene *scene)
{
    SetSignalShown(scene, 0, 0);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
}
