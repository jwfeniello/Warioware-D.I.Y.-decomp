#include "wwdiy/ship_screen.h"

void StartDisplayFade(SceneFade *, int, int, int, int);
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
    StartDisplayFade(&ship->fade, SCENE_FADE_IN, SHIP_FADE_FRAMES, 1, 1);
    ship->fade.done = gNoCallback;
}
