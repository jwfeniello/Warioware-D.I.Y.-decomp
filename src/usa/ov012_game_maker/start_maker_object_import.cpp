typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern int gMakerObject;
void SetControlVisibility(void *control, int visible), PlaceDisplayObjectAt(void *control, void *target),
    SetMotionReverse(void *control, int active), OpenMakerImportObjectPicker(MicrogameMaker *scene),
    JumpObjectMotionToEnd(void *control);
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
      PlaceDisplayObjectAt(&scene->importWidgets[IMPORT_CURSOR], object);
      gMakerObject = i;
      SetMotionReverse(&scene->objectNameList, 0);
      break;
    }
  }
  SetControlVisibility(&scene->importWidgets[IMPORT_BUTTON_OK],
                       MENU_CONTROL_BITS(&scene->importWidgets[IMPORT_CURSOR])->visible != 0);
  SetMotionReverse(&scene->costList, 0);
  OpenMakerImportObjectPicker(scene);
  JumpObjectMotionToEnd(&scene->base.widgets[0]);
}
