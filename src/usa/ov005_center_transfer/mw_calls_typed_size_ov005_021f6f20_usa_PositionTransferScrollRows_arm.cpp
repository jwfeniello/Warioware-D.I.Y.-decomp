/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaceStoreScrollThumb ov005_021f6f20_usa_PositionTransferScrollRows
/* NAMES END */
#include "wwdiy/center.h"
#define ROW_HEIGHT 40
extern "C" CenterWork *gCenterWork;
/* Offsets of the y of some storeSprites (CenterScene); the code depends on
 * them being plain numbers on a byte pointer. */
#define TRACK_Y 0x11be2            /* storeSprites[0]; the thumb's pieces follow at + 0x12B0 */
#define THUMB_Y 0x12e92            /* [CENTER_STORE_THUMB] */
#define THUMB_LAST_Y 0x13a12       /* [CENTER_STORE_THUMB + 8] */
#define THUMB_TOP_Y 0x13b82        /* [CENTER_STORE_THUMB_TOP] */
#define THUMB_BOTTOM_Y 0x13cf2     /* [CENTER_STORE_THUMB_BOTTOM] */
/* The thumb's pieces as reached from TRACK_Y. */
struct Entry {
    u8 pad[0xb0];
    short y;
    u8 end[0x170 - 0xb2];
};
struct Group {
    u8 pad[0x1200];
    Entry entries[9];
};

/* Places the scroll bar's thumb for the list's row and offset. */
extern "C" void PlaceStoreScrollThumb(u8 *scene) {
    CenterStore *store = &gCenterWork->store;
    for (int i = 0; i < 9; i++)
        *(short *)(scene + i * sizeof(MenuSprite) + THUMB_Y) = store->thumbY[i];
    *(short *)(scene + THUMB_TOP_Y) = *(short *)(scene + THUMB_Y);
    *(short *)(scene + THUMB_BOTTOM_Y) = *(short *)(scene + THUMB_LAST_Y);
    int fraction = 0;
    if (store->rowCount > 0)
        fraction = ((store->row * ROW_HEIGHT + store->scrollOffset) << 12) / ((store->rowCount - 1) * ROW_HEIGHT);
    int delta = fraction * store->thumbRange / 4096;
    for (int i = 0; i < 9; i++)
        ((Group *)(scene + i * sizeof(MenuSprite) + TRACK_Y))->entries[0].y += (short)delta;
    *(short *)(scene + THUMB_TOP_Y) += (short)delta;
    *(short *)(scene + THUMB_BOTTOM_Y) += (short)delta;
}
