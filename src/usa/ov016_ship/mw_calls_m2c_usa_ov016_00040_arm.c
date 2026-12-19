/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GoToShopForShipping ov016_021e28bc_usa_m2c
#define ReturnFromShipScreen ov016_021e2938_usa_m2c
#define ReturnToCreationEditor ov016_021e2834_usa_m2c
#define GetShipLogoAnimation ov016_021e3890_usa_m2c
#define ApplyShipZoom ov016_021e4034_usa_m2c
#define ReplaceSceneMode target_02002288
#define gScreens target_020c94f4
#define RequestSceneMode target_02002298
#define ReturnToPreviousScene target_020022b0
#define FX_Inv target_0208f6e8
#define gShopEntryBooth target_021a2b94
#define gShopEntryMessage target_021a2b98
#define gEditLock target_021a2c24
#define gShopFreshEntry target_020c0b55
#define gShopEntryHome target_021a2b67
/* NAMES END */
#include "wwdiy/ship_screen.h"

/* ReplaceSceneMode (0x02002288) is a scene manager call: it replaces
 * the current scene with the mode given (manager + 0x70, flag 0xA0);
 * RequestSceneMode (flag 0xA1) calls a scene on top, ReturnToPreviousScene
 * (flag 0xA2) returns to the scene below. */
void ReplaceSceneMode(void *manager, int mode);
void RequestSceneMode(void *manager, int mode);
void ReturnToPreviousScene(void *manager);
extern int gShopEntryBooth;              /* the shop's kind on return (shop.h) */
extern int gShopEntryMessage;
extern int gEditLock;
extern int target_021a2c60;              /* gShopEntryMode (shop.h) */
extern int gShipKind;
extern signed char gShopFreshEntry;
extern signed char target_020c0b56;
extern signed char gShopEntryHome;
extern signed char target_021a2b68;
int FX_Inv(int);

/* SHIP_CB_GO_TO_SHOP, after the description page: calls the shop (scene
 * mode 4) on top of this scene, to come back into its shelf
 * (gShopEntryMode 1) with the kind shipped, and sets four of its flags. */
void GoToShopForShipping(ShipScreen *ship) {
    RequestSceneMode(ship->base.manager, SHIP_MODE_SHOP);
    gShopEntryBooth = gShipKind;
    gShopEntryMessage = 0;
    target_021a2c60 = 1;
    gShopFreshEntry = 1;
    gShopEntryHome = 0;
    target_020c0b56 = 1;
    target_021a2b68 = 0;
}

/* SHIP_CB_RETURN and SHIP_CB_RETURN_LESSON: ends the screen, returning to
 * the scene below. */
void ReturnFromShipScreen(ShipScreen *ship) {
    ReturnToPreviousScene(ship->base.manager);
}

/* SHIP_CB_RETURN_TO_EDITOR, after the quit button's fade: replaces the
 * screen with the editor the creation came from. */
void ReturnToCreationEditor(ShipScreen *ship) {
    switch (gEditLock) {
    case SHIP_EDIT_OWN:
        switch (gShipKind) {
        default:
        case SHIP_KIND_GAME:
            ReplaceSceneMode(ship->base.manager, SHIP_MODE_GAME_EDITOR);
            return;
        case SHIP_KIND_RECORD:
            ReplaceSceneMode(ship->base.manager, SHIP_MODE_RECORD_EDITOR);
            return;
        case SHIP_KIND_COMIC:
            ReplaceSceneMode(ship->base.manager, SHIP_MODE_COMIC_EDITOR);
            return;
        }
        break;
    case SHIP_EDIT_JOB:
        ReplaceSceneMode(ship->base.manager, SHIP_MODE_JOB_EDITOR);
        return;
    }
}

/* The logo's animation: two per style, the second when the logo has the
 * package's colour. */
int GetShipLogoAnimation(ShipScreen *ship) {
    int sameColor;

    if (ship->color == ship->logoColor) {
        sameColor = 1;
    } else {
        sameColor = 0;
    }
    return sameColor + (ship->logoStyle * 2);
}

/* Applies the zoom: FX_Inv(zoom) (probably its inverse)
 * goes on the diagonal of a 2 x 2 matrix in gScreens[SCREEN_SUB] at +0x94,
 * probably the affine BG's. */
void ApplyShipZoom(ShipScreen *ship) {
    int scale;

    scale = FX_Inv(ship->zoom);
    *(int *)((unsigned char *)gScreens + 0x1BC) = scale;
    *(int *)((unsigned char *)gScreens + 0x1C0) = 0;
    *(int *)((unsigned char *)gScreens + 0x1C4) = 0;
    *(int *)((unsigned char *)gScreens + 0x1C8) = scale;
}
