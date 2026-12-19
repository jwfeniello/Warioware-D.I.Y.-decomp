/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveEventObjectSprites main_0204f5e0_usa_m2c
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
/* NAMES END */
#include "wwdiy/event_script.h"

void PlaceDisplayObject(MenuSprite *, int x, int y);
void MoveDisplayObjectTo(MenuSprite *, int x, int y, int frames, int curve);

/* Moves an object's sprites to (x, y), at once or in `frames` frames. The
 * sprites are addressed as the object plus i * 4, as in the retail code. */
void MoveEventObjectSprites(int object, unsigned short frames, int x, int y) {
    MenuSprite *sprite;
    MenuSprite *movedSprite;
    int i;
    int j;

#define SPRITE(i) (((EventObject *)(object + ((i) * 4)))->sprites[0])
    if (frames == 0) {
        i = 0;
        do {
            sprite = SPRITE(i);
            if (sprite != 0) {
                PlaceDisplayObject(sprite, x, y);
            }
            i += 1;
        } while (i < EVENT_OBJECT_SPRITES);
        return;
    }
    j = 0;
    do {
        movedSprite = SPRITE(j);
        if (movedSprite != 0) {
            MoveDisplayObjectTo(movedSprite, x, y, frames, 1);
        }
        j += 1;
    } while (j < EVENT_OBJECT_SPRITES);
}
