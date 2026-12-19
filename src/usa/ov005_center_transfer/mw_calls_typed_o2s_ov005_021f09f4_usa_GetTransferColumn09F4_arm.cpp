/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetWeeklyFileNumber ov005_021f09f4_usa_GetTransferColumn09F4
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x114];
    u8 column[8];
};

/* The file number of weekly game `index` (the 5 of "WB005"). */
extern "C" u8 *GetWeeklyFileNumber(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    u8 *width = 0;
    width = ((Layout *)width)->column;
    int count = work->store.weeklyCount;
    unsigned offset = (unsigned)width * count + index * 1;
    u8 *result = offset + work->store.weeklyData;
    return result;
}
