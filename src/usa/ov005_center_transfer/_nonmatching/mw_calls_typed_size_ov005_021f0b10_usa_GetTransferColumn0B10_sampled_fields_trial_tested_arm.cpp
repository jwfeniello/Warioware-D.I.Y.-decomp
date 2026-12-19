/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBigNameFileSize ov005_021f0b10_usa_GetTransferColumn0B10_v0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct ColumnLayout {
    u8 before[0x390];
    u8 column[1];
};

/* The file size of Big Name game `index` (a word; the column is aligned). */
extern "C" u8 *GetBigNameFileSize(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    int width = (unsigned)((ColumnLayout *)0)->column;
    int count = *(volatile int *)&work->store.bigNameCount;
    u8 *result = work->store.bigNameData + (width * count + index * 4);
    if ((unsigned)result & 3)
        result += (4 - (unsigned)result) & 3;
    return result;
}
