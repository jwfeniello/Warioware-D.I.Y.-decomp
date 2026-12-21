#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kConnectToWii gCenterSteps2[46]  /* 021e4d00 */
int StopLinkTransfers();
int ClearPartnerGoneError();
int IsPartnerGone();

/* For the steps that swap catalogs with the Wii: 1 while the last block is
 * still under way. When the link broke off it starts the search again. */
int IsWiiCatalogPending(CenterScene *scene) {
    if (IsWindowOpen(scene) == 0) {
        return 1;
    }
    if (IsPartnerGone(scene) != 0) {
        ClearPartnerGoneError(scene);
        StopLinkTransfers(scene);
        scene->requestStep = kConnectToWii;
        return 1;
    }
    if (AreHandlesDoneB(scene, 1, 1, 0) == 0) {
        return 1;
    }
    return 0;
}
