/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetWeeklyDate ov005_021f0a24_usa_GetTransferColumn0A24
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x115];
    u8 column[8];
};

/* The date weekly game `index` came to the store (DecodeStoreDate). */
extern "C" u8 *GetWeeklyDate(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    u8 *width = 0;
    width = ((Layout *)width)->column;
    int count = work->store.weeklyCount;
    unsigned offset = (unsigned)width * count + index * 3;
    u8 *result = offset + work->store.weeklyData;
    return result;
}
