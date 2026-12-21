#include "wwdiy/center_calls.h"
 ReturnToPreviousScene();
 ShutDownMpSession();
 ShowWirelessNotice();
 SelectConnectCard();
extern int gSaveManager;
extern int gSaveManagerHigh;
extern void *gMpMgr;

/* The screens are dark: ends the local wireless, returns to the scene the
 * Center was opened from and saves what changed (the counters and flags
 * mark the save dirty in gSaveManagerHigh + 0xB08). */
void FinishLeavingCenter(CenterScene *scene) {
    ShutDownMpSession(gMpMgr);
    ReturnToPreviousScene((int)scene->base.manager);
    if (((unsigned char *)&gSaveManagerHigh)[0xB08] == 0) {
        return;
    }
    WriteSaveAndWait(&gSaveManager);
}

/* The three cards of the first menu. */

/* "You can have fun using Nintendo Wi-Fi Connection." */
void SelectWfcCard(CenterScene *scene, void *card) {
    SelectConnectCard(scene, card, CENTER_CONNECTION_WFC, CENTER_MESSAGE(0x1C));
}

/* "You can exchange products with other owners of WarioWare: D.I.Y." */
void SelectDsCard(CenterScene *scene, void *card) {
    SelectConnectCard(scene, card, CENTER_CONNECTION_DS, CENTER_MESSAGE(0x1B));
}

/* The button "Wireless Communication Notice": the fade to it has ended. */
void ReopenWirelessNotice(CenterScene *scene) {
    ShowWirelessNotice(scene, 0);
}

/* "You can exchange products with WarioWare: D.I.Y. Showcase on Wii." */
void SelectWiiCard(CenterScene *scene, void *card) {
    SelectConnectCard(scene, card, CENTER_CONNECTION_WII, CENTER_MESSAGE(0x1D));
}
