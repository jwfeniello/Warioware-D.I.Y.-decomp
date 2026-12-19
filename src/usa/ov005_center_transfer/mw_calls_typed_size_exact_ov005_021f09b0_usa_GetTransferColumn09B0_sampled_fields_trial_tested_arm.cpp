/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetWeeklyFileSize ov005_021f09b0_usa_GetTransferColumn09B0_v0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;

/* The width of the columns before this one, read as a member's address. */
struct ColumnLayout {
    u8 before[0x110];
    u8 column[1];
};

/* The file size of weekly game `index` (a word; the column is aligned). */
extern "C" u8 *GetWeeklyFileSize(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    ColumnLayout *layout = 0;
    int width = (int)layout->column;
    int offset = width * *(volatile int *)&work->store.weeklyCount;
    width = index * 4;
    int entry = width;
    offset += entry;
    u8 *result = work->store.weeklyData + offset;
    if ((unsigned)result & 3)
        result += (4 - (unsigned)result) & 3;
    return result;
}
