/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseWirelessNotice ov005_021e44b0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ResumeConnectMenu ov005_021e506c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define ShowConnectMenu target_021e4690
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define StartCenterFadeIn target_02202800
#define WriteSaveAndWait target_0202c25c
#define SetSignalShown target_02201bec
#define SetCenterStep target_021fc004
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "wwdiy/center_calls.h"
extern int gSaveManagerHigh;
extern int gSaveManager;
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
