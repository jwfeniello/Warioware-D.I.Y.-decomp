#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_wireless.h"
extern SceneCallback gNoCallback;
extern SceneCallback gCenterSteps[];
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
