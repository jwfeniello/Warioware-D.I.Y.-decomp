#include "wwdiy/makermatic.h"
#include "wwdiy/save.h"

void RequestSceneMode(void *manager, int mode);
void ReturnToPreviousScene(void *manager);
void WriteSaveAndWait(SaveManager *manager);

/* gGameApp: a main binary state block (layout unknown). The byte at
 * +0x1C is set when a maker is opened from here and cleared when this
 * screen comes back (SaveRecordWithPrompt); +0x18 is probably the frame
 * counter of the editors' break reminders (wwdiy/record_home.h). */
extern unsigned char target_021a2cd4[];
#define MAKER_SESSION_OPEN 0x1C
extern SaveManager gSaveManager;
/* gSaveManager.workBuffers[1]: the creation being made, given to the
 * maker as SaveManagerHigh.writeRecord. */
extern CreationHeader gWorkCreation;
extern SaveManagerHigh gSaveManagerHigh;
/* The graphics editor's tool and colour state, reset before a game or
 * comic maker opens. */
extern short gGraphicsLastTool;
extern short gGraphicsEditColor;
extern int gGraphicsColorPage;

/* Leaves the screen (MAKERMATIC_CB_LEAVE): saves if the save changed and
 * returns to the screen below (the studio). */
void ExitMakerMatic(MakerMatic *scene) {
    if (gSaveManagerHigh.dirty != 0) {
        WriteSaveAndWait(&gSaveManager);
    }
    ReturnToPreviousScene(scene->base.manager);
}

/* Opens the comic maker (MAKERMATIC_CB_OPEN_COMIC_MAKER) on the creation in
 * workBuffers[1], with the graphics tools reset. */
void OpenComicMaker(MakerMatic *scene) {
    gGraphicsLastTool = 1;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    gSaveManagerHigh.writeRecord = &gWorkCreation;
    RequestSceneMode(scene->base.manager, MAKERMATIC_SCENE_COMIC);
    target_021a2cd4[MAKER_SESSION_OPEN] = 1;
}

/* Opens the game maker (MAKERMATIC_CB_OPEN_GAME_MAKER) likewise. */
void OpenGameMaker(MakerMatic *scene) {
    gGraphicsLastTool = 1;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    gSaveManagerHigh.writeRecord = &gWorkCreation;
    RequestSceneMode(scene->base.manager, MAKERMATIC_SCENE_GAME);
    target_021a2cd4[MAKER_SESSION_OPEN] = 1;
}

/* Opens the record maker (MAKERMATIC_CB_OPEN_RECORD_MAKER) likewise,
 * without the graphics reset. */
void OpenRecordMaker(MakerMatic *scene) {
    gSaveManagerHigh.writeRecord = &gWorkCreation;
    RequestSceneMode(scene->base.manager, MAKERMATIC_SCENE_RECORD);
    target_021a2cd4[MAKER_SESSION_OPEN] = 1;
}
