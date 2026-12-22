#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
typedef int s32;

 NNSi_G2dFontGetTextRect();
 ReleaseStoreScrollArrow();
 PressFriendRegisterWireless();
 TryProduct();

/* "Register wirelessly": opens the page that looks for the friend's DS. */
void PressRegisterWireless(void) {
    PressFriendRegisterWireless();
}

/* Scrolls the store's list; the same routine under a second entry. */
void CallUpdateTransferRecordScrollAnimation(void) {
    ReleaseStoreScrollArrow();
}

/* "Try this out?" answered with yes in the NinSoft Store: plays the game
 * just received, and comes back to the store afterwards. */
void TryStoreGame(CenterScene *scene) {
    gCenterEntry = CENTER_ENTRY_STORE;
    TryProduct(scene, SAVE_KIND_GAME);
}

/* The size of `text` (width, height) with the canvas's font and spacing
 * (NNS_G2dTextCanvasGetTextRect). */
void MeasureCanvasText(s32 *size, SceneTextCanvas *canvas, s32 text) {
    NNSi_G2dFontGetTextRect(size, canvas->font, canvas->horizontalSpacing, canvas->verticalSpacing, text);
}
