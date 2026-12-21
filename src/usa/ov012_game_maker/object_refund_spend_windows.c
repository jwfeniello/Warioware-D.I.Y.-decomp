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
