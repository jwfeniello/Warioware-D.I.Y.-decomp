typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov012_game_maker.h"

void LayoutMakerAnimationPreviews(MicrogameMaker *scene, int object, int);

/* Press handler of the object buttons of the import picker: when another
 * object is pressed, plays the select sound, moves the cursor to it, makes
 * it gMakerObject, loads its animation frames and lays out the previews
 * (021e896c), restarts the name and cost animations and greys out the OK
 * button if the object does not fit (UpdateMakerImportObjectButton). */
void SelectMakerImportObject(MicrogameMaker *scene, MakerWidget *object)
{
  if (scene->importWidgets[IMPORT_CURSOR].id == object->id) {
    return;
  }
  PlaySoundEffect(scene->sound, MAKER_SOUND_SELECT);
  scene->importWidgets[IMPORT_CURSOR].id = object->id;
  MoveDisplayObjectToObject(&scene->importWidgets[IMPORT_CURSOR], object, 8, 4);
  gMakerObject = (u32)object->id;
  LoadObjectPreviewFrames(scene);
  LayoutMakerAnimationPreviews(scene, gMakerObject, 0);
  SetMotionReverse(&scene->objectNameList, 0);
  SetMotionReverse(&scene->costList, 0);
  UpdateMakerImportObjectButton(scene);
  return;
}
