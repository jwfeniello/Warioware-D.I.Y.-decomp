/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendNewCatalog ov005_021e8218_usa_m2c_sweep_sp2p4_aggregate
#define LoadShelfHeaders target_0202b44c
#define gSaveManager target_021a2d24
#define GetKindIndex target_0220247c
#define CheckSendStopped target_021fffb4
#define IsWindowOpen target_02202b54
#define SendToPartner target_021ff5e0
#define StartDelivery target_021fae40
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForCatalogSent gCenterSteps[464]  /* 021e82e8 */
extern int gSaveManager;
extern unsigned char target_021c5d28[];    /* the headers LoadShelfHeaders collects */
int LoadShelfHeaders();
int GetKindIndex();

/* Step, receiver: the answer has gone; sends the headers of the kind that
 * has changed. The carrier takes the box back when it was returned. */
void SendNewCatalog(CenterScene *scene) {
    int route;
    int kept;

    if (CheckSendStopped(scene) != 0) {
        return;
    }
    if (IsWindowOpen(scene) == 0) {
        return;
    }
    if (scene->link->dataOut.send.base.state != CENTER_LINK_DONE) {
        return;
    }
    LoadShelfHeaders(&gSaveManager, GetKindIndex(scene->productKind));
    SendToPartner(scene, 0, target_021c5d28, CENTER_CATALOG_SIZE);
    scene->requestStep = kWaitForCatalogSent;
    if (scene->isHost != 0) {
        route = CENTER_ROUTE_DS_IN_HOST;
    } else {
        route = CENTER_ROUTE_DS_IN_GUEST;
    }
    if (scene->accepted != 0) {
        kept = 1;
    } else {
        kept = 0;
    }
    StartDelivery(scene, route, 1, kept);
    scene->deliveryTimed = 0;
    scene->deliveryTotal = CENTER_CATALOG_SIZE;
}
