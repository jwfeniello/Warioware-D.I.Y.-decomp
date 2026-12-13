/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeShipScreen ov016_021def8c_usa_range_fields
#define SetUpShipScreen target_021df020
#define ShowControlWithParams target_02012198
#define ReturnToCreationEditor target_021e2834
#define EnterShipScreenState target_021e2f24
#define gNoCallback target_020bfc00
#define gEditLock target_021a2c24
#define LoadShipSettings target_021e0464
/* NAMES END */
#include "wwdiy/ship_screen.h"

void ShowControlWithParams(SceneFade *, int, int, int, int);
void ReturnToCreationEditor(ShipScreen *, int);
void EnterShipScreenState(ShipScreen *, unsigned char);
extern SceneCallback gNoCallback;
extern int gEditLock;
extern int gShipPlaced;
void SetUpShipScreen(ShipScreen *);
void LoadShipSettings();

/* Virtual slot 13 of the ship screen; probably run when the scene is
 * resumed after the shop returns. Reloads the settings (the call passes
 * no argument: the scene is still in r0); a job the shop did not take goes
 * back to the job editor, otherwise the screen is set up again
 * (SetUpShipScreen) and continues with gShipPlaced: the description page
 * again, or the shipping animation. Then it fades in. */
void ResumeShipScreen(ShipScreen *ship) {
    LoadShipSettings();
    if ((gEditLock == SHIP_EDIT_JOB) && (gShipPlaced == 0)) {
        ReturnToCreationEditor(ship, 0);
        return;
    }
    SetUpShipScreen(ship);
    EnterShipScreenState(ship, 0U);
    ShowControlWithParams(&ship->fade, SCENE_FADE_IN, SHIP_FADE_FRAMES, 1, 1);
    ship->fade.done = gNoCallback;
}
