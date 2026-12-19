/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRegisterWireless ov005_021f81d8_usa_m2c
#define CallUpdateTransferRecordScrollAnimation ov005_021f72a4_usa_m2c
#define TryStoreGame ov005_021f6708_usa_m2c
#define MeasureCanvasText ov005_021f7e90_usa_m2c
#define NNSi_G2dFontGetTextRect target_0208a224
#define ReleaseStoreScrollArrow target_021f7120
#define PressFriendRegisterWireless target_021f81e4
#define TryProduct target_02202d18
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;

 NNSi_G2dFontGetTextRect();
 ReleaseStoreScrollArrow();
 PressFriendRegisterWireless();
 TryProduct();
extern s32 gCenterEntry;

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
