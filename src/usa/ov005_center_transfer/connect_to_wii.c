#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_wireless.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForWiiLink gCenterSteps[241]  /* 021e4db0 */
int IsMpParentFound(void *manager, unsigned int parent);
int ConnectToChosenParent(void *manager);
int GetLinkKey(CenterScene *scene);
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
