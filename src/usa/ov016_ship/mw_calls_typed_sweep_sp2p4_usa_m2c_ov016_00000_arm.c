/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartOwnSavingWindow ov016_021e07a8_usa_m2c_sweep_sp2p4_byte
#define FinishJobAndStartSavingWindow ov016_021e0984_usa_m2c_sweep_sp2p4_byte
#define GetScenePromptConfig target_0203a2dc
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/ship_screen.h"

void SetWidgetByteA6DIfPrimary(void *, int, int, int);
/* Starts the saving window's animation; the second argument picks the
 * variant (SHIP_SAVING_*). */
void GetScenePromptConfig(MenuPromptSprite *, int);
extern unsigned char gSaveManager[];
extern unsigned char gSaveManagerHigh[];
extern int gShipKind;

/* For the player's own creation: starts the saving window with the
 * variant of the kind shipped. */
void StartOwnSavingWindow(ShipScreen *ship) {
    switch (gShipKind) {
    case SHIP_KIND_GAME:
        GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_OWN);
        return;
    case SHIP_KIND_RECORD:
        GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_OWN + SHIP_SAVING_KIND_STEP);
        return;
    case SHIP_KIND_COMIC:
        GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_OWN + 2 * SHIP_SAVING_KIND_STEP);
        return;
    }
}

/* For a job: SetWidgetByteA6DIfPrimary(save, 0, SaveManager.selection[0],
 * 3), probably marking the job (its kind 0 entry) as done, then starts the
 * saving window with the job variant. */
void FinishJobAndStartSavingWindow(ShipScreen *ship) {
    SetWidgetByteA6DIfPrimary(gSaveManager, 0, *(int *)(gSaveManagerHigh + 0xB48), 3);
    switch (gShipKind) {
    case SHIP_KIND_GAME:
        GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_JOB);
        return;
    case SHIP_KIND_RECORD:
        GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_JOB + SHIP_SAVING_KIND_STEP);
        return;
    case SHIP_KIND_COMIC:
        GetScenePromptConfig(&ship->savingWindow, SHIP_SAVING_JOB + 2 * SHIP_SAVING_KIND_STEP);
        return;
    }
}
