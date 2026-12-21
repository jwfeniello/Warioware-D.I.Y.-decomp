typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gMakerWorkGame[], gMakerImportSource[];
int GetFreeObjectTileCount(u8 *game), CountObjectArtBlocks(u8 *game, int object),
    CountObjectArts(u8 *game, int object);
void SetEntryAnimation(void *control, int animation, int frame);
}

/* Greys out the import picker's OK button when the object chosen in the
 * other game has a single animation whose art does not fit in the free
 * capacity of the game being edited (with more animations the chooser
 * lets some be left out). */
extern "C" void UpdateMakerImportObjectButton(MicrogameMaker *scene) {
  int points = GetFreeObjectTileCount(gMakerWorkGame);
  u8 *const source = gMakerImportSource;
  int cost = CountObjectArtBlocks(source, scene->importWidgets[IMPORT_CURSOR].id);
  int animations = CountObjectArts(source, scene->importWidgets[IMPORT_CURSOR].id);
  int animation = (animations != 1 || points >= cost) ? 0 : MAKER_BUTTON_VIEW;
  SetEntryAnimation(&scene->importWidgets[IMPORT_BUTTON_OK], 0, animation);
}
