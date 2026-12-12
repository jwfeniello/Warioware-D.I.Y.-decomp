/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TestMicrogameObjectInRectangle itcm_01ff9a30_usa_TestMicrogameObjectInRectangle
#define GetObjectAnimationByte target_02030fec
/* NAMES END */
// Tests whether any opaque pixel of a microgame object lies inside a screen
// rectangle. Used by rule conditions such as "object touches this area".
//
// Every object keeps a 1-bit contact mask per art and frame: 64 rows of 64
// pixels, one u64 per row, bit 0 at the left. Columns outside the rectangle
// are shifted out of each row before testing it.

#include "wwdiy/microgame.h"

// Size class of an object (0 = 16x16 ... 3 = 64x64), from the microgame data.
extern "C" int GetObjectAnimationByte(u8 *game, int objectIndex);
#define GetObjectSizeClass GetObjectAnimationByte

// Converts a 20.12 fixed-point position to whole pixels.
static inline int pixel(int position) {
    return (position + 0x10000000) / 4096 - 65536;
}

// Rectangle endpoints are inclusive, in screen pixels. Returns 1 if any opaque
// pixel of the object's current frame falls inside.
extern "C" int TestMicrogameObjectInRectangle(
    const MicrogameObject *object, u8 *game, int x1, int y1, int x2, int y2) {
    int sizeClass = GetObjectSizeClass(game, object->index);
    int centerX = pixel(object->x), centerY = pixel(object->y);
    int side = (sizeClass + 1) * 16;
    // How many of the object's columns/rows lie outside each rectangle edge.
    int left = x1 - (centerX - side / 2);
    int top = y1 - (centerY - side / 2);
    int right = centerX + side / 2 - 1 - x2;
    int bottom = centerY + side / 2 - 1 - y2;
    if (left >= side || right >= side || top >= side || bottom >= side)
        return 0;
    if (top < 0) top = 0;
    if (bottom < 0) bottom = 0;
    // Masks are 64 bits wide whatever the object's size.
    right += 64 - side;
    const ContactMask &mask = object->masks[object->art][object->frame];
    for (int y = top; y < side - bottom; ++y) {
        MaskRow row = mask.rows[y];
        if (left > 0) row = (row >> left) << left;
        if (right > 0) row = (row << right) >> right;
        if (row) return 1;
    }
    return 0;
}
