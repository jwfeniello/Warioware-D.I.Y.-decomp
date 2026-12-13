/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayShelfItem ov002_021e4164_usa_ApplyMenuEntryStatusChange
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define IsValidArchiveHeader target_0202da58
#define GetItemStatus target_0202a48c
#define ActivateButtonAndPlaySound target_02037bd4
#define StartClosingFade target_021e63c8
#define SetItemStatus target_0202a478
#define WriteShelfRecord target_020401b0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern int gShopKind, gShopOption;
extern MemberCallbackRecord gShopSteps[];
int IsValidArchiveHeader(u8 *), GetItemStatus(u8 *, int, int);
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    StartClosingFade(ShopScene *, MemberCallbackRecord, int),
    SetItemStatus(u8 *, int, int, int), WriteShelfRecord(Shelf *);
}

/* Press callback of a shelf item's play button (steps 4 and 142): when
 * work buffer 0 holds a valid creation, presses the button (with gShopKind
 * as its second argument) and starts the closing transition into
 * StartMenuSelectionDetail (SHOP_STEP_PLAY_ITEM). With option 1 (the
 * built-in items) the item gets SHOP_ITEM_OPENED in the shelf's save,
 * which is then marked dirty. The shelf saves last. */
extern "C" void PlayShelfItem(ShopScene *scene, int button) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  if (data && IsValidArchiveHeader(data)) {
    ActivateButtonAndPlaySound(scene, button, gShopKind, 1, 0);
    {
      MemberCallbackRecord p = gShopSteps[SHOP_STEP_PLAY_ITEM];
      p.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
      StartClosingFade(scene, p, 0);
    }
    if (gShopOption == 1 &&
        GetItemStatus((u8 *)scene->shelf.record, gShopKind, scene->shelf.selected) !=
            SHOP_ITEM_OPENED) {
      SetItemStatus((u8 *)scene->shelf.record, gShopKind, scene->shelf.selected,
                    SHOP_ITEM_OPENED);
      gSaveManagerHigh[0xb08] = 1; /* SaveManager.dirty */
    }
    WriteShelfRecord(&scene->shelf);
  }
}
