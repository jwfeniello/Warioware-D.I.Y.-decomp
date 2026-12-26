#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"

void StartSceneBase(void);
void SetUpMakerMaticScreen(MakerMatic *scene);
void ReleaseMakerMaticResources(MakerMatic *scene);


/* Releases the screen's resources (the scene's release entry). */
void CallReleaseMakerMaticResources(MakerMatic *scene) {
    ReleaseMakerMaticResources(scene);
}

/* The scene's first entry when the screen opens from the studio: clears the
 * kind, slot and label (category screen, slot A, no label), clears the
 * header of workBuffers[0] so no import is pending, and sets the screen
 * up. */
void EnterMakerMatic(MakerMatic *scene) {
    gMakerMaticKind = MAKERMATIC_KIND_GAME;
    gMakerMaticSlot = 0;
    gMakerMaticLabel = 0;
    StartSceneBase();
    ClearCreationHeader(gSaveWorkBuffer);
    SetUpMakerMaticScreen(scene);
}
