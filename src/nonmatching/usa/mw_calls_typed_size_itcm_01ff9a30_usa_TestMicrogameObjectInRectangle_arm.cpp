// Tests whether any opaque pixel of a microgame object lies inside a screen
// rectangle. Used by rule conditions such as "object touches this area".
//
// Every object keeps a 1-bit contact mask per art and frame: 64 rows of 64
// pixels, one u64 per row, bit 0 at the left. Columns outside the rectangle
// are shifted out of each row before testing it.

typedef unsigned char u8;
typedef unsigned long long MaskRow;

// One frame of an object's contact mask.
struct ContactMask {
    MaskRow rows[64];
};

// The fields of a microgame object this routine reads (0x2a14 bytes in all).
// Positions are 20.12 fixed point.
struct MicrogameObject {
    u8 header[8];
    int x, y;                      // 0x08: centre of the object
    u8 motionState[0x40];
    int index;                     // 0x50: object number in the microgame (0-14)
    int art;                       // 0x54: which of the object's 4 arts is shown
    u8 animationState[8];
    int frame;                     // 0x60: current frame of that art (0-3)
    u8 animationTiming[0x8c];
    ContactMask masks[4][5];       // 0xf0: [art][frame]; frame 4 is all frames ORed
};

#define OFFSET_OF(type, field) ((int)&((type *)0)->field)
typedef char CheckIndexOffset[OFFSET_OF(MicrogameObject, index) == 0x50 ? 1 : -1];
typedef char CheckMaskOffset[OFFSET_OF(MicrogameObject, masks) == 0xf0 ? 1 : -1];

// Size class of an object (0 = 16x16 ... 3 = 64x64), from the microgame data.
extern "C" int target_02030fec(u8 *game, int objectIndex);
#define GetObjectSizeClass target_02030fec

// Converts a 20.12 fixed-point position to whole pixels.
static inline int pixel(int position) {
    return (position + 0x10000000) / 4096 - 65536;
}

// Rectangle endpoints are inclusive, in screen pixels. Returns 1 if any opaque
// pixel of the object's current frame falls inside.
extern "C" int itcm_01ff9a30_usa_TestMicrogameObjectInRectangle(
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
