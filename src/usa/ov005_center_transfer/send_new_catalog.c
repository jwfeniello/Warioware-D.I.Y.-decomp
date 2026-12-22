#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov005_center_transfer.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForCatalogSent gCenterSteps[464]  /* 021e82e8 */
extern unsigned char target_021c5d28[];    /* the headers LoadShelfHeaders collects */
int LoadShelfHeaders();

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
