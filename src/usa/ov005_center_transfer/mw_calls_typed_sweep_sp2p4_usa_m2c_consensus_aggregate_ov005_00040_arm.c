/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForWiiLink ov005_021e4db0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gMpMgr target_021a2b34
#define GetTransferChannelMode target_0201dc78
#define GetChannelCurrentState target_0201e16c
#define ExchangeNames target_021ff878
#define ClearLinkError target_021ff934
#define IsWindowOpen target_02202b54
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kConnectToWii gCenterSteps[180]  /* 021e4d00 */
#define kSwapGameCatalogsWithWii gCenterSteps2[47]  /* 021e4ed4 */
extern void *gMpMgr;
int GetTransferChannelMode(void *manager);
int GetChannelCurrentState(void *manager);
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
    mode = GetTransferChannelMode(manager);
    if ((mode != 2) && (mode != 3) && (mode != 4)) {
    } else {
        ended = 1;
    }
    if (ended != 0) {
        ClearLinkError(scene);
        scene->requestStep = kConnectToWii;
        return;
    }
    if (GetChannelCurrentState(manager) == 0) {
        return;
    }
    ExchangeNames(scene);
    scene->requestStep = kSwapGameCatalogsWithWii;
}
