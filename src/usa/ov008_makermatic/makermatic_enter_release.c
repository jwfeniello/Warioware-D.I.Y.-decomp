#include "wwdiy/makermatic.h"

void ClearCreationHeader(void *buffer);
void StartSceneBase(void);
void SetUpMakerMaticScreen(MakerMatic *scene);
void ReleaseSceneResources_021dfc30(MakerMatic *scene);

/* gSaveManager.workBuffers[0] (wwdiy/save.h), where the shop hands back an
 * imported creation. */
extern unsigned char gSaveWorkBuffer[];

/* Releases the screen's resources (the scene's release entry). */
void CallReleaseSceneResources_021dfc30(MakerMatic *scene) {
    ReleaseSceneResources_021dfc30(scene);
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
