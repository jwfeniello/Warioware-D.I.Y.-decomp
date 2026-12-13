/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMakerImportObject ov012_021e4854_usa_ghidra_stack
#define SetAnimationActive target_0200ee2c
#define UpdateMakerImportObjectButton target_021e9488
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define LoadObjectPreviewFrames target_021e7208
#define LayoutMakerAnimationPreviews target_021e896c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern int gMakerObject;
void PlaySoundEffect(void *sound, int effect);
void SetAnimationActive(void *control, int active);
void MoveSpriteToObjectPos(void *sprite, void *target, int, int);
void LoadObjectPreviewFrames(MicrogameMaker *scene);
void LayoutMakerAnimationPreviews(MicrogameMaker *scene, int object, int);
void UpdateMakerImportObjectButton(MicrogameMaker *scene);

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
  MoveSpriteToObjectPos(&scene->importWidgets[IMPORT_CURSOR], object, 8, 4);
  gMakerObject = (u32)object->id;
  LoadObjectPreviewFrames(scene);
  LayoutMakerAnimationPreviews(scene, gMakerObject, 0);
  SetAnimationActive(&scene->objectNameList, 0);
  SetAnimationActive(&scene->costList, 0);
  UpdateMakerImportObjectButton(scene);
  return;
}
