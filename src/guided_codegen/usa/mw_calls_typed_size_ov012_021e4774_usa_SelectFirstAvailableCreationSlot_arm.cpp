/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMakerObjectImport ov012_021e4774_usa_SelectFirstAvailableCreationSlot
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define OpenMakerImportObjectPicker target_021e45a8
#define MoveControlToControl target_0200ef78
#define SeekControlAnimationToEnd target_0200e360
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern int gMakerObject;
void SetControlVisibility(void *control, int visible), MoveControlToControl(void *control, void *target),
    SetAnimationActive(void *control, int active), OpenMakerImportObjectPicker(MicrogameMaker *scene),
    SeekControlAnimationToEnd(void *control);
}

/* Starts an object import, once the other game is shown: the cursor goes
 * to the first object button of the import picker that is not locked
 * (that object becomes gMakerObject and its name is redrawn), the OK
 * button is shown only if the cursor is, and the picker opens
 * (OpenMakerImportObjectPicker). The bits are read as bit fields;
 * `flags & MAKER_LOCKED` compiles to a different test. */
extern "C" void StartMakerObjectImport(MicrogameMaker *scene) {
  SetControlVisibility(&scene->importWidgets[IMPORT_CURSOR], 0);
  for (int i = 0; i < MAKER_OBJECTS; ++i) {
    MakerWidget *object = &scene->importWidgets[i];
    if (!MENU_CONTROL_BITS(object)->locked) {
      SetControlVisibility(&scene->importWidgets[IMPORT_CURSOR], 1);
      scene->importWidgets[IMPORT_CURSOR].id = i;
      MoveControlToControl(&scene->importWidgets[IMPORT_CURSOR], object);
      gMakerObject = i;
      SetAnimationActive(&scene->objectNameList, 0);
      break;
    }
  }
  SetControlVisibility(&scene->importWidgets[IMPORT_BUTTON_OK],
                       MENU_CONTROL_BITS(&scene->importWidgets[IMPORT_CURSOR])->visible != 0);
  SetAnimationActive(&scene->costList, 0);
  OpenMakerImportObjectPicker(scene);
  SeekControlAnimationToEnd(&scene->base.widgets[0]);
}
