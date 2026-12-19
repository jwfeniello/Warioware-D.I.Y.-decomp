/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsWiiCatalogPending ov005_021e4e54_usa_m2c_sweep_sp2p4_aggregate
#define StopLinkTransfers target_021ff8f0
#define ClearPartnerGoneError target_021ff968
#define IsPartnerGone target_021ff5a0
#define IsWindowOpen target_02202b54
#define AreHandlesDoneB target_021ffa80
/* NAMES END */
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
