/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenShipPageAfterFade ov016_021e2688_usa_point_update
#define __dynamic_cast target_020b6384
#define JumpObjectMotionToEnd target_0200e360
#define gShipFiles target_021e419c
#define str_Menu_Ship target_021e6108
#define SetRomDirectory target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define StartDisplayFade target_02012198
#define OpenShipPackagePage target_021e2ffc
#define OpenShipLogoPage target_021e3470
#define OpenShipLockPage target_021e390c
#define OpenShipDescriptionPage target_021e3dec
/* NAMES END */
#include "wwdiy/ship_screen.h"
#define NULL 0

/* data_ov016_021e419c, the screen's file name table; byte 0x1C holds the
 * name ShipB1.NCGR. */
extern unsigned char gShipFiles[];
#define SHIP_FILE_SHIPB1 0x1C
extern SceneCallback gShipCallbacks[];
/* The C++ type descriptors __dynamic_cast converts between (gTypeInfoCDisplayObject and
 * typeinfo_CDisplayObjectFade, probably the fade's class). */
extern int target_020c0544;
extern int target_020c0570;
extern unsigned char str_Menu_Ship[];  /* "Menu/Ship" */
SceneFade *__dynamic_cast(SceneFade *, int *, int *, int);
unsigned int JumpObjectMotionToEnd(void *);
void SetRomDirectory(unsigned char *);
void LoadCharacterGraphicsFile(int, char *, int, int);
void StartDisplayFade(SceneFade *, int, int, int, unsigned char);
void OpenShipPackagePage(ShipScreen *);
void OpenShipLogoPage(ShipScreen *);
void OpenShipLockPage(ShipScreen *);
void OpenShipDescriptionPage(ShipScreen *);

/* SHIP_CB_OPEN_FIRST_PAGE, SHIP_CB_OPEN_PAGE_BACK and SHIP_CB_OPEN_PAGE_NEXT,
 * the fade's `done` after it faded out: unlocks the screen and opens
 * nextPage (coming from the intro, ShipB1.NCGR is loaded on main OBJ
 * first), puts the buttons and SceneBase.widgets[0] at the end of their
 * animations, makes nextPage the page and fades in (SHIP_CB_FADE_IN_DONE). */
void OpenShipPageAfterFade(ShipScreen *ship, SceneFade *fade) {
    int i;
    unsigned int page;

    SetRomDirectory(str_Menu_Ship);
    ship->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    if (fade != NULL) {
        fade = __dynamic_cast(fade, &target_020c0544, &target_020c0570, -1);
    }
    if (fade != NULL) {
        page = ship->nextPage;
        switch (page) {
        default:
            break;
        case SHIP_PAGE_PACKAGE:
            if (ship->page == SHIP_PAGE_START) {
                LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, *(char **)(gShipFiles + SHIP_FILE_SHIPB1), 0, 1);
            }
            OpenShipPackagePage(ship);
            break;
        case SHIP_PAGE_LOGO:
            OpenShipLogoPage(ship);
            break;
        case SHIP_PAGE_LOCK:
            OpenShipLockPage(ship);
            break;
        case SHIP_PAGE_DESCRIPTION:
            OpenShipDescriptionPage(ship);
            break;
        }
        i = 0;
        do {
            JumpObjectMotionToEnd(&ship->navButtons[i]);
            i += 1;
        } while (i < SHIP_NAV_BUTTONS);
        JumpObjectMotionToEnd(&ship->base.widgets[0]);
        ship->page = ship->nextPage;
        StartDisplayFade(fade, SCENE_FADE_IN, SHIP_FADE_FRAMES, 1, 1);
        SHIP_SET_CALLBACK(fade->done, SHIP_CB_FADE_IN_DONE);
    }
}
