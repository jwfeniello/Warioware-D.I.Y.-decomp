/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunOnPartnerWhenAccepted ov005_021fe648_usa_dispatch
#define HasPartnerAccepted target_021fea1c
/* NAMES END */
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
