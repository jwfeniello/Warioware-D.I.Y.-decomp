/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerImportSource ov012_021e6d6c_usa_ConfigureSceneMode
#define RequestSceneMode target_02002298
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
/* Scene 4's entry globals (wwdiy/shop.h). */
#define gShopEntryMode target_021a2c60   /* 2: from a creation screen */
#define gShopEntryBooth target_021a2b94
#define gShopFreshEntry target_020c0b55  /* 1: start from the default place */
/* gShopEntryMessage: the shop's message is 0x50008 + it: "Select the game you
 * want to import a background (1) / an object (2) from", "Select the
 * product you want to import a phrase from" (3). */
#define gShopImportMessage target_021a2b98
/* gShopEntryHome, data_020c0b56, data_021a2b68: shop flags, set for a
 * phrase (wwdiy/shop.h; probably the music shelves). */
#define gShopFlag2b67 target_021a2b67
#define gShopFlag0b56 target_020c0b56
#define gShopFlag2b68 target_021a2b68
#define SHOP_ENTRY_CREATION 2
#define SHOP_IMPORT_BACKGROUND 1
#define SHOP_IMPORT_OBJECT 2
#define SHOP_IMPORT_PHRASE 3
extern "C" {
extern u8 target_0219f010[], gShopFreshEntry, gShopFlag0b56, gShopFlag2b67, gShopFlag2b68;
extern int gShopEntryBooth, gShopImportMessage, gShopEntryMode, gMakerArtItem, gMakerTab;
void RequestSceneMode(void *manager, int mode);
}

/* Callback of the import button once the screen has faded out
 * (MAKER_CB_OPEN_IMPORT_SOURCE): opens scene 4 to choose the game to
 * import from, from its default place, asking for a background or an
 * object on the art tab and a phrase on the music tab. */
extern "C" void OpenMakerImportSource(MicrogameMaker *scene) {
  RequestSceneMode(scene->base.manager, MAKER_SCENE_IMPORT);
  gShopEntryBooth = 0;
  gShopEntryMode = SHOP_ENTRY_CREATION;
  gShopFreshEntry = 1;
  switch (gMakerTab) {
  case MAKER_TAB_ART: {
    int message = SHOP_IMPORT_BACKGROUND;
    gShopFlag2b67 = 0;
    gShopFlag2b68 = gShopFlag0b56 = 0;
    if (gMakerArtItem)
      message = SHOP_IMPORT_OBJECT;
    gShopImportMessage = message;
    break;
  }
  case MAKER_TAB_MUSIC:
    gShopFlag2b67 = 1;
    gShopFlag0b56 = 1;
    gShopFlag2b68 = 1;
    gShopImportMessage = SHOP_IMPORT_PHRASE;
    break;
  }
  target_0219f010[MAKER_SYSTEM_BUSY] = 0;
}
