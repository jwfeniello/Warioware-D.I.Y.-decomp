/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSceneResources_021dfc30 ov008_021ded34_usa_m2c
#define EnterMakerMatic ov008_021dec58_usa_m2c
#define ClearBuffer100 target_0202d760
#define CallInitializeScenePromptControls target_0203566c
#define SetUpMakerMaticScreen target_021df038
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define gSaveWorkBuffer target_021a5d24
/* NAMES END */
#include "wwdiy/makermatic.h"

void ClearBuffer100(void *buffer);
void CallInitializeScenePromptControls(void);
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
    CallInitializeScenePromptControls();
    ClearBuffer100(gSaveWorkBuffer);
    SetUpMakerMaticScreen(scene);
}
