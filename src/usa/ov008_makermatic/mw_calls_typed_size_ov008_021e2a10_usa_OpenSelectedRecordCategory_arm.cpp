/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenShopForImport ov008_021e2a10_usa_OpenSelectedRecordCategory
#define gShopEntryBooth target_021a2b94
#define gShopEntryMode target_021a2c60
#define gShopFreshEntry target_020c0b55
#define gShopEntryHome target_021a2b67
#define RequestSceneMode target_02002298
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
/* The shop's state (main binary bss, ov002), set up for an import: the
 * kind, and values whose meaning is not known here. */
extern int gShopEntryBooth, gShopEntryMode, target_021a2b98;
extern u8 gShopFreshEntry, gShopEntryHome, target_020c0b56, target_021a2b68;
void RequestSceneMode(void *, int);
}

/* Opens the shop to import a creation (MAKERMATIC_CB_OPEN_SHOP, after the
 * import button's fade): requests scene mode 4 and sets the shop's state
 * for the kind (data_021a2b94 = kind, gShopEntryMessage = 0, 4 or 6 and
 * data_021a2b68 = 0, 1 or 0 by kind, the others fixed). The creation the
 * shop hands back is stored by SaveRecordWithPrompt. */
extern "C" void OpenShopForImport(MakerMatic *scene) {
  RequestSceneMode(scene->base.manager, MAKERMATIC_SCENE_SHOP);
  gShopEntryBooth = gMakerMaticKind;
  gShopEntryMode = 2;
  gShopFreshEntry = 1;
  gShopEntryHome = 0;
  target_020c0b56 = 1;
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    target_021a2b98 = 0;
    target_021a2b68 = 0;
    break;
  case MAKERMATIC_KIND_RECORD:
    target_021a2b98 = 4;
    target_021a2b68 = 1;
    break;
  case MAKERMATIC_KIND_COMIC:
    target_021a2b98 = 6;
    target_021a2b68 = 0;
    break;
  }
}
