/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachSpriteWidgetToVector main_020114b0_usa_cppvirtual
#define AddDisplayChild target_02010eb0_a2
#define SetSpriteAnimParams target_020118bc_a4
/* NAMES END */
#include "wwdiy/display.h"

extern "C" void AddDisplayChild(void *container, void *child);
extern "C" void SetSpriteAnimParams(void *sprite, int cells, int animations, int charName);

/* Sets up `count` sprites of an array and adds them to `container`: each
 * gets the cell and animation banks and OAM character number, is placed
 * from its record of `layouts` (APPLY_LAYOUT, callbacks run on `receiver`),
 * and gets its index as `id`. */
extern "C" void AttachSpriteWidgetToVector(void *container, DisplaySpriteControl *sprites, const DisplayLayout *layouts, int count,
                                           void *receiver, int cells, int animations, int charName)
{
  for (int i = 0; i < count; i++) {
    DisplaySpriteControl *sprite = &sprites[i];
    SetSpriteAnimParams(sprite, cells, animations, charName);
    DISPLAY_VIRTUAL(sprite)->ApplyLayout(&layouts[i], receiver);
    sprite->object.id = i;
    AddDisplayChild(container, sprite);
  }
}
