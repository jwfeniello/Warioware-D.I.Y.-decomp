#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepFinishWiiShipping;
extern "C" SceneCallback gCenterStepWaitForWiiCatalog;
#define kGuardWiiShipShelf_2 gCenterSteps[398]  /* 021e9638 */
#define kFinishWiiShipping gCenterStepFinishWiiShipping  /* 021ea128 */
#define kWaitForWiiCatalog gCenterStepWaitForWiiCatalog  /* 021ea0e8 */
#define kGuardWiiShipShelf_1 gCenterSteps[395]  /* 021e9638 */
extern "C" void FinishWiiShipping(CenterScene *);

/* Shipping: the carrier returns from the Wii, with or without the box;
 * when the Wii's catalog has changed, the new one is received meanwhile. */
extern "C" void ShowWiiStockingResult(CenterScene *scene) {
  int command = scene->wiiCommand;
  switch (command) {
  case CENTER_LINK_NONE:
    break;
  case CENTER_LINK_KEPT: {
    StartDelivery(scene, CENTER_ROUTE_WII_OUT, 1, 0);
    MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WII_OUT_BACK);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
    SceneCallback onClose = kGuardWiiShipShelf_2;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, carrier, onClose);
    StartLinkStep(scene, kFinishWiiShipping);
    FinishWiiShipping(scene);
    break;
  }
  case CENTER_LINK_RETURNED:
  case CENTER_LINK_KEPT_CATALOG: {
    int kind = *(volatile int *)&scene->productKind;   /* volatile: the retail code loads it early */
    unsigned char *catalogs = scene->catalogData;
    ReceiveFromPartner(scene, 0, kind * CENTER_CATALOG_SIZE + catalogs, CENTER_CATALOG_SIZE);
    StartLinkStep(scene, kWaitForWiiCatalog);
    StartDelivery(scene, CENTER_ROUTE_WII_OUT, 1, command == CENTER_LINK_KEPT_CATALOG);
    scene->deliveryTotal = CENTER_CATALOG_SIZE;
    scene->deliveryTimed = 0;
    MenuSprite *carrier = ShowCarriers(scene, CENTER_CARRIER_WII_OUT_BACK);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x48)), carrier, &scene->baseWindow1);
    SceneCallback onClose = kGuardWiiShipShelf_1;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, carrier, onClose);
    break;
  }
  default:
    scene->linkFailed = 1;
    break;
  }
}
