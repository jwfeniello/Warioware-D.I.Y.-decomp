#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForNewCatalog gCenterSteps[502]  /* 021e6f8c */

/* The product's kind, read as volatile: the partner's DS fills it in while the
 * scene runs (BeginReceiving asks for it). */
#define RECEIVED_KIND(scene) (*(volatile int *)&(scene)->productKind)

/* Step, sender: the partner has put the product on a shelf or returned it
 * (`accepted`). The carrier comes back, with the box when it was returned,
 * while the partner's new catalog of that kind is received. */
extern "C" void ReceiveNewCatalog(CenterScene *scene) {
  if (!CheckReceiveStopped(scene) && scene->link->dataIn.recv.base.state == CENTER_LINK_DONE) {
    StartDelivery(scene, scene->isHost ? CENTER_ROUTE_DS_OUT : CENTER_ROUTE_DS_OUT_B, 1, scene->accepted != 0);
    scene->deliveryTimed = 0;
    scene->deliveryTotal = CENTER_CATALOG_SIZE;
    int kind = RECEIVED_KIND(scene);
    ReceiveFromPartner(scene, 0, scene->catalogData + kind * CENTER_CATALOG_SIZE, CENTER_CATALOG_SIZE);
    scene->requestStep = kWaitForNewCatalog;
    ShowCarriers(scene, CENTER_CARRIER_DS_OUT_BACK);
  }
}
