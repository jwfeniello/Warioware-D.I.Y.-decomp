#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Callback)();
extern "C" int HasPartnerAccepted(CenterScene *, int, int, int);

/* This player has accepted: once the partner has, too, runs onPartner, which
 * starts the exchange. */
extern "C" void RunOnPartnerWhenAccepted(CenterScene *scene) {
  if (!HasPartnerAccepted(scene, 1, 1, 1))
    return;
  Callback &start = *(Callback *)&scene->onPartner;
  (scene->*start)();
}
