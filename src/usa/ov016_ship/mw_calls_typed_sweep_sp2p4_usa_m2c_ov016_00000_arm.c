/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartOwnSavingWindow ov016_021e07a8_usa_m2c_sweep_sp2p4_byte
#define FinishJobAndStartSavingWindow ov016_021e0984_usa_m2c_sweep_sp2p4_byte
#define StartSaveJob target_0203a2dc
#define SetJobStatus target_0202a4c8
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/ship_screen.h"

void SetJobStatus(void *, int, int, int);
/* Starts the saving window's animation; the second argument picks the
 * variant (SHIP_SAVING_*). */
void StartSaveJob(MenuPromptSprite *, int);
extern unsigned char gSaveManager[];
extern unsigned char gSaveManagerHigh[];
extern int gShipKind;

/* For the player's own creation: starts the saving window with the
 * variant of the kind shipped. */
void StartOwnSavingWindow(ShipScreen *ship) {
    switch (gShipKind) {
    case SHIP_KIND_GAME:
        StartSaveJob(&ship->savingWindow, SHIP_SAVING_OWN);
        return;
    case SHIP_KIND_RECORD:
        StartSaveJob(&ship->savingWindow, SHIP_SAVING_OWN + SHIP_SAVING_KIND_STEP);
        return;
    case SHIP_KIND_COMIC:
        StartSaveJob(&ship->savingWindow, SHIP_SAVING_OWN + 2 * SHIP_SAVING_KIND_STEP);
        return;
    }
}

/* For a job: SetJobStatus(save, 0, SaveManager.selection[0],
 * 3), probably marking the job (its kind 0 entry) as done, then starts the
 * saving window with the job variant. */
void FinishJobAndStartSavingWindow(ShipScreen *ship) {
    SetJobStatus(gSaveManager, 0, *(int *)(gSaveManagerHigh + 0xB48), 3);
    switch (gShipKind) {
    case SHIP_KIND_GAME:
        StartSaveJob(&ship->savingWindow, SHIP_SAVING_JOB);
        return;
    case SHIP_KIND_RECORD:
        StartSaveJob(&ship->savingWindow, SHIP_SAVING_JOB + SHIP_SAVING_KIND_STEP);
        return;
    case SHIP_KIND_COMIC:
        StartSaveJob(&ship->savingWindow, SHIP_SAVING_JOB + 2 * SHIP_SAVING_KIND_STEP);
        return;
    }
}
