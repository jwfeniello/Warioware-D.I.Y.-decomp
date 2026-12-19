/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBigNameTiles ov005_021f0a90_usa_GetTransferColumn0A90
/* NAMES END */
#include "wwdiy/center.h"
#define BIG_NAME_TILES 640         /* 20 tiles of 4 bits a pixel */
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x100];
    u8 column[8];
};

/* The picture of the maker's name of Big Name game `index`, 20 tiles
 * (LoadTransferColumnTiles copies them to OBJ VRAM). */
extern "C" u8 *GetBigNameTiles(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    Layout *layout = 0;
    int entry = index * BIG_NAME_TILES;
    unsigned offset = (unsigned)layout->column;
    offset *= work->store.bigNameCount;
    offset += entry;
    return work->store.bigNameData + offset;
}
