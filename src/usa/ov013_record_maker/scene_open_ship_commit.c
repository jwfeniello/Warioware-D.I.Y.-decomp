#include "wwdiy/record_home.h"

/* Declared returning int, as the matched source had them (implicit int). */
int ReplaceSceneMode();
int RequestSceneMode();
int ReturnToPreviousScene();
int UpdateSavedCreationCopy();
int WriteSaveAndWait();
int InitBlankRecord();
int CancelPromptWindow();
extern unsigned char target_0219f010[];
extern int gSaveManager;
extern int gSaveWorkBuffer;        /* gSaveManager.workBuffers[0] */
extern int target_021b5d24;
extern SaveManagerHigh gSaveManagerHigh;
/* Set before the ship scene; probably the kind of creation to ship
 * (SAVE_KIND_RECORD), and two settings of that scene. */
extern int gShipKind;
extern int gShipPlaced;
extern signed char gShipShowIntro;

/* The handler of the third menu button after the fade
 * (HOME_HANDLER_OPEN_SCENE_25): calls scene mode 25, keeping this screen
 * on the scene stack. */
void OpenScene25(RecordHome *home) {
    RequestSceneMode(home->base.manager, RECORD_HOME_SCENE_25);
}

/* Runs when the saving window of "Save?" closes (HOME_HANDLER_SAVED):
 * hides the window, calls UpdateSavedCreationCopy with save buffer
 * gWorkCreation and clears the busy flag; the screen stays. */
void RestoreSaveDataBufferSlot1(void) {
    CancelPromptWindow();
    UpdateSavedCreationCopy(&gSaveManager, &target_021b5d24, 1);
    target_0219f010[HOME_SYSTEM_BUSY] = 0;
}

/* Runs after "Ship it?" and the fade (HOME_HANDLER_GO_SHIP): replaces this
 * screen with scene mode 28 after setting three globals for it. */
void GoToShipScene(RecordHome *home) {
    ReplaceSceneMode(home->base.manager, RECORD_HOME_SCENE_SHIP);
    gShipKind = SAVE_KIND_RECORD;
    gShipPlaced = 0;
    gShipShowIntro = 1;
    target_0219f010[HOME_SYSTEM_BUSY] = 0;
}

/* (tempo + 6) * 341 for the shown record's tempo: probably a playback
 * speed, as BPM / 10 * 341 (BPM = 60 + 10 * tempo). */
int GetSpeedScaledValue(void) {
    RecordFile *record = (RecordFile *)gSaveManagerHigh.writeRecord;
    return ((unsigned char)record->song.tempo + 6) * 0x155;
}

/* Leaves the screen (HOME_HANDLER_LEAVE): returns to the screen below,
 * resets the record work buffer (InitBlankRecord), clears the busy flag
 * and writes the save if it is dirty. */
void ExitSceneAndCommitSave_021e19b8(RecordHome *home) {
    ReturnToPreviousScene(home->base.manager);
    InitBlankRecord(&gSaveWorkBuffer);
    target_0219f010[HOME_SYSTEM_BUSY] = 0;
    if (gSaveManagerHigh.dirty == 0) {
        return;
    }
    WriteSaveAndWait(&gSaveManager);
}
