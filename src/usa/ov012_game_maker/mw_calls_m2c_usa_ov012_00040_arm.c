/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerObjectRefundWindow ov012_021e5c30_usa_m2c
#define DrawMakerObjectSpendWindow ov012_021e5c20_usa_m2c
#define CallShowCreationModePanelB ov012_021e44dc_usa_m2c
#define CallShowCreationModePanelA ov012_021e3f20_usa_m2c
#define CallOpenMakerImportAnimationChooser ov012_021e4ea8_usa_m2c
#define DrawMakerObjectCostWindow target_021e5b30
#define RestoreMakerPanels target_021e3f2c
#define OpenMakerImportAnimationChooser target_021e4c38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_maker.h"

 RestoreMakerPanels();
 OpenMakerImportAnimationChooser();
 DrawMakerObjectCostWindow();

/* DrawMakerObjectCostWindow(scene, 0). */
void DrawMakerObjectRefundWindow(MicrogameMaker *scene) {
    DrawMakerObjectCostWindow(scene, 0);
}

/* DrawMakerObjectCostWindow(scene, 1). */
void DrawMakerObjectSpendWindow(MicrogameMaker *scene) {
    DrawMakerObjectCostWindow(scene, 1);
}

/* Callback wrappers: RestoreMakerPanels (or 021e4c38) on the scene. */
void CallShowCreationModePanelB(MicrogameMaker *scene) {
    RestoreMakerPanels(scene);
}

void CallShowCreationModePanelA(MicrogameMaker *scene) {
    RestoreMakerPanels(scene);
}

/* A callback wrapper: opens the animation chooser of an object import. */
void CallOpenMakerImportAnimationChooser(MicrogameMaker *scene) {
    OpenMakerImportAnimationChooser(scene);
}
