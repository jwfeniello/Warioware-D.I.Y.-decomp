// Pixel-exact collision test between two microgame objects.
//
// Every object keeps a 1-bit contact mask per art and frame (built when the
// microgame loads): 64 rows of 64 pixels, one u64 per row, bit 0 at the left.
// The two masks are aligned by the objects' on-screen positions and ANDed row
// by row; any shared opaque pixel counts as touching.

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

// Returns 1 if a and b share an opaque pixel. With allFrames set, the union of
// every animation frame is used instead of the current frame.
extern "C" int itcm_01ff97f0_usa_TestMicrogameObjectOverlap(u8 *aBytes, u8 *game,
                                                            u8 *bBytes,
                                                            int allFrames) {
    MicrogameObject *a = (MicrogameObject *)aBytes;
    MicrogameObject *b = (MicrogameObject *)bBytes;
    // Both masks are tested at a's size; rows past b's own size are empty.
    int sizeA = (GetObjectSizeClass(game, a->index) + 1) * 16;
    int sizeB = (GetObjectSizeClass(game, b->index) + 1) * 16;
    int ax = pixel(a->x), bx = pixel(b->x), ay = pixel(a->y), by = pixel(b->y);
    // How far b's mask is shifted relative to a's, and how many of a's rows
    // to skip at the bottom.
    int dx = -((ax - sizeA / 2) - (bx - sizeB / 2));
    int dy = -((ay - sizeA / 2) - (by - sizeB / 2));
    int bottom = (ay + sizeA / 2) - (by + sizeB / 2);
    if (dx >= sizeA)
        return 0;
    if (((ax + sizeA / 2) - (bx + sizeB / 2)) >= sizeA)
        return 0;
    if (dy >= sizeA)
        return 0;
    if (bottom >= sizeA)
        return 0;
    int top = dy;
    if (top < 0)
        top = 0;
    if (bottom < 0)
        bottom = 0;
    int frameA = allFrames ? 4 : a->frame, frameB = allFrames ? 4 : b->frame;
    MaskRow *rowsA = a->masks[a->art][frameA].rows;
    MaskRow *rowsB = b->masks[b->art][frameB].rows;
    for (int i = top; i < sizeA - bottom; ++i) {
        MaskRow shifted = dx >= 0 ? rowsB[i - dy] << dx : rowsB[i - dy] >> -dx;
        if (rowsA[i] & shifted)
            return 1;
    }
    return 0;
}
