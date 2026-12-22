typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
/* The shelf's control flags: bit 7 SHOP_SHELF_SAVING. */
struct ShelfFlags {
  u8 rest : 7, saving : 1;
};
/* ShowSelectedMenuMessage_data_021ed410: the message of each kind and option, to which the
 * shelf page is added. */
struct Messages {
  int ids[3][3];
};
extern "C" {
extern Messages target_021ed410;
extern u8 gTutorialScript[];
int HasItemInRow(ShopScene *, int, int, int, int);
}

/* Shelf callback (Shelf.onPageChange, SHOP_STEP_SELECTED_MESSAGE): in
 * entry mode 0, unless the shelf is saving, shows the message about the
 * shelf position in the message window while no tutorial runs: message
 * 0x50024 + kind, or for option 0 or a page with records
 * (HasItemInRow) the table's message for the kind and option plus
 * the page. */
extern "C" void ShowSelectedMenuMessage(ShopScene *scene) {
  if (((ShelfFlags *)&scene->shelf.list.flags)->saving || gShopEntryMode != 0)
    return;
  int kind = gShopKind, option = gShopOption;
  int msg = 0x50024 + kind;
  if (!option ||
      HasItemInRow(scene, kind, option, scene->shelf.page, 0)) {
    Messages messages = target_021ed410;
    msg = (messages.ids[gShopKind][gShopOption]);
    msg += scene->shelf.page;
  }
  if (IsTutorialScriptDone(gTutorialScript))
    SetMessageWindowText(scene->base.messageWindow, GetMessageString(gMessageBank, msg));
}
