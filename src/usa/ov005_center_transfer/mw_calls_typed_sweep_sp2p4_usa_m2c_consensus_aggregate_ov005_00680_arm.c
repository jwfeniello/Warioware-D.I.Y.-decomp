/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitRefusalSent ov005_021fe778_usa_m2c_consensus_sweep_sp2p4_aggregate
#define CloseLinkNow ov005_021ffbb4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gMpMgr target_021a2b34
#define IsMpSessionOff target_0201dc28
#define AreHandlesDone target_021fe940
#define CloseLink target_021ff514
#define StopLinkTransfers target_021ff8f0
#define ClearLinkError target_021ff934
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
extern void *gMpMgr;
int IsMpSessionOff(void *);
int AreHandlesDone(CenterScene *, int commands, int send, int receive);
void CloseLink(CenterScene *, int);
void StopLinkTransfers(CenterScene *);
void ClearLinkError(CenterScene *);

/* Waits until the "no" has been sent. */
void WaitRefusalSent(CenterScene *scene) {
    if (AreHandlesDone(scene, 1, 1, 0) == 0) {
        return;
    }
    scene->requestStep = gCenterSteps[45] /* CloseRefusalWindow */;
}

/* Stops the transfers and closes the link; as a step, until the wireless
 * hardware is off. */
void CloseLinkNow(CenterScene *scene) {
    ClearLinkError(scene);
    StopLinkTransfers(scene);
    CloseLink(scene, 0);
    if (IsMpSessionOff(gMpMgr) == 0) {
        return;
    }
    scene->requestStep = gNoCallback;
}
