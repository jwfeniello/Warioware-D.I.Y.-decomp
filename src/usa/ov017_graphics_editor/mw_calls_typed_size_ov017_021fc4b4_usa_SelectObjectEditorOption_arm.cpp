/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectSize ov017_021fc4b4_usa_SelectObjectEditorOption
#define SetEntryAnimation target_02011960
#define GetArtBlocksPerFrame target_02031868
#define gSaveManagerHigh target_021cad24
#define PlaySoundEffect target_02005ba4
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
void SetEntryAnimation(GraphicsWidget *, int, int), PlaySoundEffect(GraphicsSound *, int);
/* (n + 1) squared: the 16x16 cells of one frame of an object of size n. */
unsigned GetArtBlocksPerFrame(unsigned);
unsigned GetFreeObjectTileCount(u8 *);
}

#define SOUND_SELECT 5

/* Press handler of the four size buttons of the object size picker (id =
 * size): unless the size is already chosen, makes it objectSize, sets
 * frameCost to (size + 1) squared, moves the cursor onto the button, shows
 * the size on sizeIcon, greys out the OK button (animation 2) when one
 * frame of that size does not fit the free object tiles, and plays sound 5. */
extern "C" void SelectObjectSize(GraphicsObjectMenu *menu, GraphicsWidget *button) {
  if (menu->objectSize == button->id)
    return;
  menu->objectSize = button->id;
  menu->frameCost = GetArtBlocksPerFrame(menu->objectSize);
  SetEntryAnimation(&menu->sizePickerWidgets[SIZE_PICKER_CURSOR], 0, button->id);
  short y = button->y;
  short x = button->x;
  menu->sizePickerWidgets[SIZE_PICKER_CURSOR].x = x;
  menu->sizePickerWidgets[SIZE_PICKER_CURSOR].y = y;
  SetEntryAnimation(&menu->sizeIcon, 0, menu->objectSize);
  int size = button->id;
  unsigned capacity = GetFreeObjectTileCount(gSaveManagerHigh.game);
  int available = capacity >= GetArtBlocksPerFrame(size);
  SetEntryAnimation(&menu->sizePickerWidgets[SIZE_PICKER_OK], 0, available ? 0 : 2);
  PlaySoundEffect(&menu->soundEffects, SOUND_SELECT);
}
