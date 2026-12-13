/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveSceneStateAndRelease ov002_021dff84_usa_context
#define ReleaseSceneResources_021e1964 target_021e1964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/shop.h"

/* Declared without a prototype, as the matched code was compiled. */
 ReleaseSceneResources_021e1964();
extern s32 gShopShelfPage;
extern s32 gShopSlot;
extern u32 gShopView;

/* Vtable slot 12, run when the shop is left: in the shelf view it keeps the
 * shelf's page and slot for the next visit, then frees the scene's
 * resources. */
void SaveSceneStateAndRelease(ShopScene *scene) {
    if (gShopView == SHOP_VIEW_SHELF) {
        gShopShelfPage = scene->shelf.page;
        gShopSlot = scene->shelf.selected;
    }
    ReleaseSceneResources_021e1964(scene);
}
