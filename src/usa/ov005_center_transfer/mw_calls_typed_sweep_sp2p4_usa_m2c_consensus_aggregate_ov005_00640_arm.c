/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnCaseTurned ov005_021fd308_usa_m2c_consensus_sweep_sp2p4_aggregate
#define HostWaitForPartner ov005_021fdbf0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gMpMgr target_021a2b34
#define StartMpParentSession target_0201dce8
#define CountActiveChannelsFrom1 target_0201ddec
#define GetLinkKey target_021ff568
#define IsWindowOpen target_02202b54
#define ResetTransferFlags target_0201de74
#define ExchangeNames target_021ff878
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern void *gMpMgr;
int StartMpParentSession(void *, int key, signed char);
int CountActiveChannelsFrom1(void *);                  /* children connected */
int GetLinkKey(CenterScene *);
int IsWindowOpen(CenterScene *);
void ResetTransferFlags(void *);                       /* stops accepting children, probably */
void ExchangeNames(CenterScene *);

/* The case has slid in after it was turned: turns the sub screen's display
 * windows off and drops the callback. */
void OnCaseTurned(CenterScene *scene) {
    gScreens[SCREEN_SUB].windowEnable = 0;
    scene->packageCase.onScroll = gNoCallback;
}

/* "Be the Host", once the window "Searching for someone to connect with..." is
 * open: starts a parent session and waits for the first player to join; then
 * the two exchange their names. */
void HostWaitForPartner(CenterScene *scene) {
    MpMgr *session;

    if (IsWindowOpen(scene) == 0) {
        return;
    }
    session = gMpMgr;
    if (session->parentMode == 0) {
        StartMpParentSession(session, GetLinkKey(scene), 1);
        return;
    }
    if (CountActiveChannelsFrom1(session) == 0) {
        return;
    }
    ResetTransferFlags(session);
    ExchangeNames(scene);
    scene->requestStep = gCenterSteps[204] /* HostExchangeNames */;
}
