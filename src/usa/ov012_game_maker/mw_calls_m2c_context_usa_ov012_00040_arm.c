/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToMakerImportPicker ov012_021e5764_usa_context
#define OpenMakerImportObjectPicker target_021e45a8
#define JumpObjectMotionToMiddle target_0200e460
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define OpenMakerImportAnimationChooser target_021e4c38
#define gSaveManagerHigh target_021cad24
#define CountObjectArts target_02031408
/* NAMES END */
typedef int s32;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"

s32 JumpObjectMotionToMiddle();
s32 JumpObjectMotionToForwardEnd();
s32 SetMotionReverse();
s32 OpenMakerImportObjectPicker();
s32 OpenMakerImportAnimationChooser();
extern SaveManagerHigh gSaveManagerHigh;
extern s32 CountObjectArts();
extern s32 gMakerObject;

/* Opens and restarts a widget's animation. */
#define RESTART(widget) \
    JumpObjectMotionToForwardEnd(widget); \
    SetMotionReverse(widget, 1); \
    JumpObjectMotionToMiddle(widget)

/* Shows the animations of the chosen object: with two or more animations
 * the list (021e4c38) and importAnimationWidgets[28]/[29]; otherwise the copy screen's
 * object picker (OpenMakerImportObjectPicker) and its buttons 17/18. */
void ReturnToMakerImportPicker(MicrogameMaker *scene) {
    if (CountObjectArts(gSaveManagerHigh.writeRecord, gMakerObject) >= 2) {
        OpenMakerImportAnimationChooser(scene);
        RESTART(&scene->importAnimationWidgets[28]);
        RESTART(&scene->importAnimationWidgets[29]);
        return;
    }
    OpenMakerImportObjectPicker(scene);
    RESTART(&scene->importWidgets[IMPORT_BUTTON_OK]);
    RESTART(&scene->importWidgets[IMPORT_BUTTON_BACK]);
}
