#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern void *gMpMgr;
int StartMpParentSession(void *, int key, signed char);
int CountMpChildren(void *);                  /* children connected */
int GetLinkKey(CenterScene *);
int IsWindowOpen(CenterScene *);
void CloseMpEntry(void *);                       /* stops accepting children, probably */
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
    if (CountMpChildren(session) == 0) {
        return;
    }
    CloseMpEntry(session);
    ExchangeNames(scene);
    scene->requestStep = gCenterSteps[204] /* HostExchangeNames */;
}
