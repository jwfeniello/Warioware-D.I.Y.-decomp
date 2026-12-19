/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollShelfBackground main_0203fd00_usa_m2c_abi_sweep_sp2p4_byte
#define GetShelfSlotX main_020402fc_usa_m2c_abi_sweep_sp2p4_natural
#define GetTilemapCellAddress target_020099ec
#define MIi_CpuCopyFast target_020955c4
#define GetDisplayObjectX target_0200eed4
/* NAMES END */
#include "wwdiy/menu_ui.h"

#define SECOND_REG(value) ((unsigned int)((unsigned long long)(value) >> 32))
extern unsigned long long target_020b3f68_pair(); /* _s32_div_f, both results */
#define REMAINDER(value, divisor) SECOND_REG(target_020b3f68_pair(value, divisor))

int MIi_CpuCopyFast();
short GetDisplayObjectX();
int GetTilemapCellAddress();

#define SHELF_TOP_ROW 3            /* BG2's rows 3-20 show the shelf */
#define SHELF_BG_ROWS 18
#define SHELF_HALF_BYTES 0x480     /* 32 x 18 cells */

/* Scrolls the shelf's background with the strip: copies the two 32-tile
 * wide pieces of the shelf's tilemap (unknownE4) that are in view into the
 * two halves of main BG2, the even piece always left. Does nothing without
 * that tilemap. */
void ScrollShelfBackground(Shelf *shelf) {
    int scroll;
    int tiles;
    int rightHalf;
    int leftHalf;
    int piece;

    if (shelf->unknownE4 == 0) {
        return;
    }
    leftHalf = GetTilemapCellAddress(&gMainBg2, 0, SHELF_TOP_ROW);
    rightHalf = GetTilemapCellAddress(&gMainBg2, 0x20, SHELF_TOP_ROW);
    scroll = 0 - GetDisplayObjectX(&shelf->strip);
    tiles = (scroll / 8) - 4;
    piece = tiles / 32;
    if (piece & 1) {
        MIi_CpuCopyFast((int *)GetTilemapCellAddress(shelf->unknownE4, 0, (piece + 1) * SHELF_BG_ROWS), leftHalf, SHELF_HALF_BYTES);
        MIi_CpuCopyFast((int *)GetTilemapCellAddress(shelf->unknownE4, 0, piece * SHELF_BG_ROWS), rightHalf, SHELF_HALF_BYTES);
        return;
    }
    MIi_CpuCopyFast((int *)GetTilemapCellAddress(shelf->unknownE4, 0, piece * SHELF_BG_ROWS), leftHalf, SHELF_HALF_BYTES);
    MIi_CpuCopyFast((int *)GetTilemapCellAddress(shelf->unknownE4, 0, (piece + 1) * SHELF_BG_ROWS), rightHalf, SHELF_HALF_BYTES);
}

/* The x of slot `slot` of a page on the strip; the extra slot's when `page`
 * is past the last one. */
short GetShelfSlotX(Shelf *shelf, unsigned char slot, int page) {
    if (page >= shelf->pageCount) {
        return SHELF_EXTRA_SLOT_X;
    }
    return (short)((page * SHELF_PAGE_WIDTH) + 0x30 + (REMAINDER(slot, SHELF_COLUMNS) << 5));
}
