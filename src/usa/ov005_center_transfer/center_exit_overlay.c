#include "wwdiy/center.h"
/* The questions the scene factory asks ov005 (CreateScene,
 * UnloadSceneOverlays), CCenter's exit slot and a text helper. */

 UnusedTransferHook();
 ReleaseScreenTilemaps();
 FreeCenterScreen();
extern int gMessageBank;
extern unsigned char gLid[];
extern int gCenterEntry;
void *GetMessageString();

/* Copies the full-width space of message 0x0700AF, three bytes. */
void CopyWideSpace(signed char *text) {
    signed char *space;

    space = GetMessageString(&gMessageBank, CENTER_MESSAGE(0xAF));
    text[0] = space[0];
    text[1] = space[1];
    text[2] = space[2];
}

/* CCenter's virtual slot 12: the screen is left. The scene stays in r0. */
void ExitCenterScene(void) {
    FreeCenterScreen();
}

/* The Center's overlay goes away while the player will come back to it
 * (gCenterEntry was set): the lid may put the DS to sleep again, probably
 * (gLid byte 5 bit 7). */
void LeaveCenterNetworkIdle(void) {
    if (gCenterEntry == CENTER_ENTRY_START) {
        return;
    }
    ReleaseScreenTilemaps();
    UnusedTransferHook();
    gLid[5] |= 0x80;
}

/* 1 when the Center is left only for a while, to try a product or change
 * the connection settings: the network overlay (ov030) stays loaded. */
int IsReturningToCenter(void) {
    if (gCenterEntry != CENTER_ENTRY_START) {
        return 1;
    }
    return 0;
}

/* 0 when it is left for the connection settings: scene mode 8 needs ov005
 * itself, so it stays too. */
int IsCenterOverlayNeeded(void) {
    if (gCenterEntry != CENTER_ENTRY_WFC_SETTINGS) {
        return 1;
    }
    return 0;
}
