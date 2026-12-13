/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenScene25 ov013_021e1ae4_usa_m2c
#define RestoreSaveDataBufferSlot1 ov013_021e1a04_usa_m2c
#define GoToShipScene ov013_021e1a38_usa_m2c
#define GetSpeedScaledValue ov013_021e2088_usa_m2c
#define ExitSceneAndCommitSave_021e19b8 ov013_021e19b8_usa_m2c
#define gSaveManager target_021a2d24
#define CopyFromSaveDataBuffer target_0202b2ec
#define InitBlankRecord target_02031ebc
#define gSaveManagerHigh target_021cad24
#define ReplaceSceneMode target_02002288
#define RequestSceneMode target_02002298
#define ReturnToPreviousScene target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
#define CancelPromptWindow target_020387d4
#define gSaveWorkBuffer target_021a5d24
#define gShipKind target_021a2c90
#define gShipPlaced target_021a2ca0
#define gShipShowIntro target_020c0b54
/* NAMES END */
#include "wwdiy/record_home.h"

/* Declared returning int, as the matched source had them (implicit int). */
int ReplaceSceneMode();
int RequestSceneMode();
int ReturnToPreviousScene();
int CopyFromSaveDataBuffer();
int CommitSaveWithWorkerSync();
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
 * hides the window, calls CopyFromSaveDataBuffer with save buffer
 * data_021b5d24 and clears the busy flag; the screen stays. */
void RestoreSaveDataBufferSlot1(void) {
    CancelPromptWindow();
    CopyFromSaveDataBuffer(&gSaveManager, &target_021b5d24, 1);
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
    CommitSaveWithWorkerSync(&gSaveManager);
}
