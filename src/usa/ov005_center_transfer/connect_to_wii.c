#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForWiiLink gCenterSteps[241]  /* 021e4db0 */
extern unsigned char *gMpMgr;              /* wwdiy/multiplayer.h */
int IsMpParentFound(void *manager, unsigned int parent);
int ChooseMpParent(void *manager, unsigned int parent);
int ConnectToChosenParent(void *manager);
int GetLinkKey(CenterScene *scene);
unsigned char StartMpChildSearch(void *manager, int kind);
void ExchangeNames(CenterScene *scene);

/* Step: searches as a child; the first of three parents that has been seen
 * for 60 frames and can be joined is taken. */
void ConnectToWii(CenterScene *scene) {
    unsigned char *manager;
    unsigned int parent;

    manager = gMpMgr;
    if (manager[0x23c4] == 0) {                /* not searching yet */
        StartMpChildSearch(manager, GetLinkKey(scene));
        return;
    }
    parent = 0;
    while (parent < 3U) {
        if ((IsMpParentFound(manager, parent) != 0) && (ChooseMpParent(manager, parent) != 0) &&
            (ConnectToChosenParent(manager) != 0)) {
            ExchangeNames(scene);
            scene->requestStep = kWaitForWiiLink;
            return;
        }
        parent += 1;
    }
    return;
}
