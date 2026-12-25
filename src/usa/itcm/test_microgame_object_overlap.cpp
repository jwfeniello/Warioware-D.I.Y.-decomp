// Pixel-exact collision test between two microgame objects.
//
// Every object keeps a 1-bit contact mask per art and frame (built when the
// microgame loads): 64 rows of 64 pixels, one u64 per row, bit 0 at the left.
// The two masks are aligned by the objects' on-screen positions and ANDed row
// by row; any shared opaque pixel counts as touching.

#include "wwdiy/microgame.h"

// Size class of an object (0 = 16x16 ... 3 = 64x64), from the microgame data.
extern "C" int GetObjectSize(u8 *game, int objectIndex);

// Converts a 20.12 fixed-point position to whole pixels.
static inline int pixel(int position) {
    return (position + 0x10000000) / 4096 - 65536;
}

// The frame that is all animation frames ORed together.
#define ALL_FRAMES 4

// Returns 1 if a and b share an opaque pixel. With allFrames set, the union of
// every animation frame is used instead of the current frame.
extern "C" int TestMicrogameObjectOverlap(MicrogameObject *a, u8 *game, MicrogameObject *b,
                                          int allFrames) {
    // Both masks are tested at a's size; rows past b's own size are empty.
    int sizeA = (GetObjectSize(game, a->index) + 1) * 16;
    int sizeB = (GetObjectSize(game, b->index) + 1) * 16;
    // How far b's mask is shifted relative to a's, and how far a reaches past
    // b on the other side: the columns and rows of a without a partner.
    int bx = pixel(b->x);
    int ax = pixel(a->x);
    int left = -((ax - sizeA / 2) - (bx - sizeB / 2));
    int right = (ax + sizeA / 2) - (bx + sizeB / 2);
    int by = pixel(b->y);
    int ay = pixel(a->y);
    int top = -((ay - sizeA / 2) - (by - sizeB / 2));
    int bottom = (ay + sizeA / 2) - (by + sizeB / 2);
    if (left >= sizeA)
        return 0;
    if (right >= sizeA)
        return 0;
    if (top >= sizeA)
        return 0;
    if (bottom >= sizeA)
        return 0;
    int first = top < 0 ? 0 : top;
    bottom = bottom < 0 ? 0 : bottom;
    int end = sizeA - bottom;
    MaskRow *rowsA = a->masks[a->art][allFrames ? ALL_FRAMES : a->frame].rows;
    MaskRow *rowsB = b->masks[b->art][allFrames ? ALL_FRAMES : b->frame].rows;
    for (int i = first; i < end; ++i) {
        int j = i - top;
        if (left >= 0) {
            if (rowsA[i] & (rowsB[j] << left))
                return 1;
        } else {
            if (rowsA[i] & (rowsB[j] >> -left))
                return 1;
        }
    }
    return 0;
}
