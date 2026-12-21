#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForNewCatalog gCenterSteps[502]  /* 021e6f8c */

/* Step, sender: the partner has put the product on a shelf or returned it
 * (`accepted`). The carrier comes back, with the box when it was returned,
 * while the partner's new catalog of that kind is received. */
extern "C" void ReceiveNewCatalog(CenterScene *scene) {
  if (!CheckReceiveStopped(scene) && scene->link->dataIn.recv.base.state == CENTER_LINK_DONE) {
    StartDelivery(scene, !scene->isHost, 1, scene->accepted != 0);
    scene->deliveryTimed = 0;
    scene->deliveryTotal = CENTER_CATALOG_SIZE;
    ReceiveFromPartner(scene, 0, scene->catalogData + scene->productKind * CENTER_CATALOG_SIZE,
                             CENTER_CATALOG_SIZE);
    scene->requestStep = kWaitForNewCatalog;
    ShowCarriers(scene, CENTER_CARRIER_DS_OUT_BACK);
  }
}
