/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationList ov012_021e5764_usa_context
#define OpenMakerImportObjectPicker target_021e45a8
#define ResetAnimationIfActive target_0200e460
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define OpenMakerImportAnimationChooser target_021e4c38
#define gSaveManagerHigh target_021cad24
#define CountObjectAnimations target_02031408
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#include "wwdiy/microgame_maker.h"

 ResetAnimationIfActive();
 CloseControlIfOpen();
 SetAnimationActive();
 OpenMakerImportObjectPicker();
 OpenMakerImportAnimationChooser();
extern M2C_UNK gSaveManagerHigh;
extern s32 CountObjectAnimations();
extern s32 gMakerObject;

/* Opens and restarts a widget's animation. */
#define RESTART(widget) \
    CloseControlIfOpen(widget); \
    SetAnimationActive(widget, 1); \
    ResetAnimationIfActive(widget)

/* Shows the animations of the chosen object: with two or more animations
 * the list (021e4c38) and importAnimationWidgets[28]/[29]; otherwise the copy screen's
 * object picker (OpenMakerImportObjectPicker) and its buttons 17/18. */
void RefreshObjectAnimationList(MicrogameMaker *scene) {
    if (CountObjectAnimations(M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET), gMakerObject) >= 2) {
        OpenMakerImportAnimationChooser(scene);
        RESTART(&scene->importAnimationWidgets[28]);
        RESTART(&scene->importAnimationWidgets[29]);
        return;
    }
    OpenMakerImportObjectPicker(scene);
    RESTART(&scene->importWidgets[IMPORT_BUTTON_OK]);
    RESTART(&scene->importWidgets[IMPORT_BUTTON_BACK]);
}
