/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReopenMakerImportSource ov012_021e6e4c_usa_ast
#define RequestSceneMode target_02002298
/* NAMES END */
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
/* Scene 4's entry globals (wwdiy/shop.h). */
#define gShopEntryMode target_021a2c60   /* 2: from a creation screen */
#define gShopEntryBooth target_021a2b94
#define gShopFreshEntry target_020c0b55  /* 1: start from the default place */
/* data_021a2b98: the shop's message is 0x50008 + it: "Select the game you
 * want to import a background (1) / an object (2) from", "Select the
 * product you want to import a phrase from" (3). */
#define gShopImportMessage target_021a2b98
/* data_021a2b67, data_020c0b56, data_021a2b68: shop flags, set for a
 * phrase (wwdiy/shop.h; probably the music shelves). */
#define gShopFlag2b67 target_021a2b67
#define gShopFlag0b56 target_020c0b56
#define gShopFlag2b68 target_021a2b68
#define SHOP_ENTRY_CREATION 2
#define SHOP_IMPORT_BACKGROUND 1
#define SHOP_IMPORT_OBJECT 2
#define SHOP_IMPORT_PHRASE 3
extern u8 target_0219f010[];
extern s32 gShopEntryBooth;
extern s32 gShopImportMessage;
extern s32 gShopEntryMode;
extern s32 gMakerArtItem;
extern s32 gMakerTab;
extern s8 gShopFreshEntry;
extern s8 gShopFlag0b56;
extern s8 gShopFlag2b67;
extern s8 gShopFlag2b68;
void RequestSceneMode(void *manager, s32 mode);

/* Opens scene 4 again to choose another game to import from (the back
 * button of the object picker, the second button of "Import the background
 * from <game>?"): as ConfigureSceneMode, but the shop keeps its place. */
void ReopenMakerImportSource(MicrogameMaker *scene)
{
  s32 message;
  RequestSceneMode(scene->base.manager, MAKER_SCENE_IMPORT);
  message = SHOP_IMPORT_OBJECT;
  gShopEntryBooth = 0;
  gShopEntryMode = SHOP_ENTRY_CREATION;
  gShopFreshEntry = 0;
  gShopFlag2b67 = 0;
  switch (gMakerTab)
  {
    case MAKER_TAB_ART:
      gShopFlag2b68 = (gShopFlag0b56 = 0);
      if (gMakerArtItem == MAKER_ART_BACKGROUND)
      {
        message = SHOP_IMPORT_BACKGROUND;
      }
      gShopImportMessage = message;
      break;

    case MAKER_TAB_MUSIC:
      gShopFlag0b56 = 1;
      gShopFlag2b68 = 1;
      gShopImportMessage = SHOP_IMPORT_PHRASE;
      break;

  }

  target_0219f010[MAKER_SYSTEM_BUSY] = 0;
}
