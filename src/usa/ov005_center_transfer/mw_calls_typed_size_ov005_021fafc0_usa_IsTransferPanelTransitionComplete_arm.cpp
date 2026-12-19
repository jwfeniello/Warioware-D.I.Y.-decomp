/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsDeliveryPastEnd ov005_021fafc0_usa_IsTransferPanelTransitionComplete
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" CenterDelivery gCenterDeliveries[];

/* Whether the delivery has reached its end: the carrier has crossed the
 * screen and, when leaving, the pile of boxes it walks from has scrolled to
 * its place. */
extern "C" int IsDeliveryPastEnd(CenterScene *scene) {
  CenterDelivery *delivery = gCenterDeliveries + scene->deliveryRoute;
  if (!scene->deliveryReturns) {
    MenuSprite *boxes = &scene->topSprites[CENTER_TOP_BOXES];
    if (MENU_CONTROL_BITS(boxes)->visible && delivery->boxesX != boxes->x)
      return 0;
  }
  return scene->carrierX > 0x100 * CENTER_DELIVERY_PIXEL;
}
