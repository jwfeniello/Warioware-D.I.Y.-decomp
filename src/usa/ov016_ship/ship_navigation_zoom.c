#include "wwdiy/ship_screen.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"

extern int target_021a2c60;              /* gShopEntryMode (shop.h) */
extern signed char target_020c0b56;
extern signed char target_021a2b68;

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
