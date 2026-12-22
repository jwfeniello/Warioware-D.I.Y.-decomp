#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"
extern int gSaveManagerHigh;
void ShowConnectMenu(CenterScene *scene, int show, int enter, int moving);

/* The notice has faded out: the first menu again; saves that it was read. */
void CloseWirelessNotice(CenterScene *scene) {
    SetControlVisibility(&scene->cards[CENTER_CARD_CLIP], 1);
    SetControlVisibility(&scene->noticeList, 0);
    scene->focused = 0;
    ShowConnectMenu(scene, 1, 1, 0);
    StartCenterFadeIn(scene, gNoCallback);
    if (((unsigned char *)&gSaveManagerHigh)[0xB08] == 0) {
        return;
    }
    WriteSaveAndWait(&gSaveManager);
}

/* The search for a Wii is over without one: the first menu takes input
 * again, with the Wii card's text. */
void ResumeConnectMenu(CenterScene *scene) {
    SetSignalShown(scene, 0, 0);
    SetCenterStep(scene, 0, gNoCallback);
    scene->root.flags &= ~SCENE_CONTROL_LOCKED;
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x1D)), 0);
}
