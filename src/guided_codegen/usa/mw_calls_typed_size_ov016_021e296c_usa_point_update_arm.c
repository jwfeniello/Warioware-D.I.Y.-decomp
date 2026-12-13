/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShipIntro ov016_021e296c_usa_point_update
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define SetShipPageWindow target_021e4064
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/ship_screen.h"

extern SceneCallback gShipCallbacks[];
void SetControlVisibility(void *, int);
void RestartControlAnimation(void *, unsigned short);
void SetWidgetListVisibility(void *, int);
void SetShipPageWindow(ShipScreen *, unsigned int);

/* Starts the intro (gShipShowIntro): sub BG3 instead of BG0, the window
 * of the first pages, previewList shown with its sprites hidden, and after
 * 30 frames preview[0]'s `done` SHIP_CB_INTRO_FIRST. The volatile accesses
 * keep the retail load order. */
void StartShipIntro(ShipScreen *ship) {
    ((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers =
        (((volatile ScreenSettings *)gScreens)[SCREEN_SUB].layers & ~SCREEN_LAYER_BG0) | SCREEN_LAYER_BG3;
    SetShipPageWindow(ship, 0U);
    SetControlVisibility(&ship->previewList, 1);
    SetWidgetListVisibility(&ship->previewList, 0);
    ship->preview[0].imageF4 = 0;
    ship->preview[1].imageF4 = 0;
    ship->preview[2].imageF4 = 0;
    RestartControlAnimation(&ship->preview[0], 30U);
    {
        SceneCallback entry;
        entry.function = ((volatile SceneCallback *)gShipCallbacks)[SHIP_CB_INTRO_FIRST].function;
        entry.adjust = ((volatile SceneCallback *)gShipCallbacks)[SHIP_CB_INTRO_FIRST].adjust - SCENE_CALLBACK_ADJUST;
        ship->preview[0].done = entry;
    }
}
