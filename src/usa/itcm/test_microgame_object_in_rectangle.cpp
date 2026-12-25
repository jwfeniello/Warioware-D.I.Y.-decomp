// Tests whether any opaque pixel of a microgame object lies inside a screen
// rectangle. Used by rule conditions such as "object touches this area".
//
// Every object keeps a 1-bit contact mask per art and frame: 64 rows of 64
// pixels, one u64 per row, bit 0 at the left. Columns outside the rectangle
// are shifted out of each row before testing it.

#include "wwdiy/microgame.h"

// Size class of an object (0 = 16x16 ... 3 = 64x64), from the microgame data.
extern "C" int GetObjectSize(u8 *game, int objectIndex);

// Converts a 20.12 fixed-point position to whole pixels.
static inline int pixel(int position) {
    return (position + 0x10000000) / 4096 - 65536;
}

// Rectangle endpoints are inclusive, in screen pixels. Returns 1 if any opaque
// pixel of the object's current frame falls inside.
extern "C" int TestMicrogameObjectInRectangle(const MicrogameObject *object, u8 *game, int x1,
                                              int y1, int x2, int y2) {
    int size = (GetObjectSize(game, object->index) + 1) * 16;
    // How many of the object's columns/rows lie outside each rectangle edge.
    int x = pixel(object->x);
    int left = -((x - size / 2) - x1);
    int right = (x + size / 2 - 1) - x2;
    int y = pixel(object->y);
    int top = -((y - size / 2) - y1);
    int bottom = (y + size / 2 - 1) - y2;
    if (left >= size)
        return 0;
    if (right >= size)
        return 0;
    if (top >= size)
        return 0;
    if (bottom >= size)
        return 0;
    int first = top < 0 ? 0 : top;
    bottom = bottom < 0 ? 0 : bottom;
    int end = size - bottom;
    const MaskRow *rows = object->masks[object->art][object->frame].rows;
    // Masks are 64 bits wide whatever the object's size.
    right += 64 - size;
    for (int i = first; i < end; ++i) {
        MaskRow row = rows[i];
        if (left > 0) {
            row >>= left;
            row <<= left;
        }
        if (right > 0) {
            row <<= right;
            row >>= right;
        }
        if (row)
            return 1;
    }
    return 0;
}
