/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EditShelfItem ov002_021e4058_usa_ConfirmSelectedMenuEntry
#define CanUseSelectedMenuEntry target_021ec65c
#define IsCurrentEntryFlagSet target_021ec6a8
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
int IsValidArchiveHeader(u8 *), GetItemStatus(u8 *, int, int),
    CanUseSelectedMenuEntry(ShopScene *);
void ActivateButtonAndPlaySound(ShopScene *, int, int, int, int),
    StartClosingFade(ShopScene *, MemberCallbackRecord, int),
    SetItemStatus(u8 *, int, int, int), WriteShelfRecord(Shelf *);
}
extern "C" int IsCurrentEntryFlagSet(ShopScene *);

/* Press callback of a shelf item's edit button (steps 14 and 143): when
 * work buffer 0 holds a valid creation that may be used
 * (CanUseSelectedMenuEntry) and the booth's kind can be edited
 * (IsCurrentEntryFlagSet: not comics, and SaveRecord.unknown06b6[kind]
 * set), presses the button and starts the closing transition into
 * StartSelectedMenuSequence (SHOP_STEP_EDIT_ITEM, the kind's editor). With
 * option 1 (the built-in items) the item gets SHOP_ITEM_OPENED in the
 * shelf's save, which is then marked dirty. The shelf saves last. */
extern "C" void EditShelfItem(ShopScene *scene, int button) {
  u8 *data = gSaveManager + 0x3000; /* SaveManager.workBuffers[0] */
  if (data && IsValidArchiveHeader(data) && CanUseSelectedMenuEntry(scene) &&
      IsCurrentEntryFlagSet(scene)) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    {
      MemberCallbackRecord p = gShopSteps[SHOP_STEP_EDIT_ITEM];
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
