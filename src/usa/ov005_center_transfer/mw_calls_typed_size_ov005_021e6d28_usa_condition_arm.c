/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendProductKind ov005_021e6d28_usa_condition
#define SendToPartner target_021ff5e0
#define StartDelivery target_021fae40
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSendProduct gCenterSteps[505]  /* 021e6d9c */

/* Step, sender: tells the kind of the product; the carrier sets out on the
 * top screen. */
void SendProductKind(CenterScene *scene) {
    int route;

    scene->productKind = scene->previewKind;
    SendToPartner(scene, 0, &scene->productKind, 4);
    {
        switch (scene->isHost) {
        default:
            route = CENTER_ROUTE_DS_OUT;
            break;
        case 0:
            route = CENTER_ROUTE_DS_OUT_B;
            break;
        }
    }
    StartDelivery(scene, route, 0, 0);
    scene->deliveryTimed = 0;
    scene->requestStep = kSendProduct;
}
