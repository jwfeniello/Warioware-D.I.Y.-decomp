#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kConnectToWii gCenterSteps[180]  /* 021e4d00 */
#define kSwapGameCatalogsWithWii gCenterSteps2[47]  /* 021e4ed4 */
int GetMpError(void *manager);
int IsMpConnected(void *manager);
void ExchangeNames(CenterScene *scene);
void ClearLinkError(CenterScene *scene);

/* Step: waits until the Wii has accepted the connection, then sends the
 * player's name. When the attempt ended in between, searches again. */
void WaitForWiiLink(CenterScene *scene) {
    int mode;
    int ended;
    void *manager;

    if (IsWindowOpen(scene) == 0) {
        return;
    }
    ended = 0;
    manager = gMpMgr;
    mode = GetMpError(manager);
    if ((mode != 2) && (mode != 3) && (mode != 4)) {
    } else {
        ended = 1;
    }
    if (ended != 0) {
        ClearLinkError(scene);
        scene->requestStep = kConnectToWii;
        return;
    }
    if (IsMpConnected(manager) == 0) {
        return;
    }
    ExchangeNames(scene);
    scene->requestStep = kSwapGameCatalogsWithWii;
}
