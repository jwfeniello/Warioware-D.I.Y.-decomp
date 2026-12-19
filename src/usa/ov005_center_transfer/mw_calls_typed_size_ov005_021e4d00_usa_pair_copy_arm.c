/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConnectToWii ov005_021e4d00_usa_pair_copy
#define gMpMgr target_021a2b34
#define IsChannelCounterAbove60 target_0201df68
#define CopyChannelPeerRecord target_0201dffc
#define ConnectToChosenParent target_0201e050
#define GetLinkKey target_021ff568
#define StartMpChildSearch target_0201de8c
#define ExchangeNames target_021ff878
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForWiiLink gCenterSteps[241]  /* 021e4db0 */
extern unsigned char *gMpMgr;              /* wwdiy/multiplayer.h */
int IsChannelCounterAbove60(void *manager, unsigned int parent);
int CopyChannelPeerRecord(void *manager, unsigned int parent);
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
        if ((IsChannelCounterAbove60(manager, parent) != 0) && (CopyChannelPeerRecord(manager, parent) != 0) &&
            (ConnectToChosenParent(manager) != 0)) {
            ExchangeNames(scene);
            scene->requestStep = kWaitForWiiLink;
            return;
        }
        parent += 1;
    }
    return;
}
