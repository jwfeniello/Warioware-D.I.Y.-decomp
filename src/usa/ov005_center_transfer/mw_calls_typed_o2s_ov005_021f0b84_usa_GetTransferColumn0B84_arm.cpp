/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBigNameDate ov005_021f0b84_usa_GetTransferColumn0B84
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x395];
    u8 column[8];
};

/* The date Big Name game `index` came to the store. */
extern "C" u8 *GetBigNameDate(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    u8 *width = 0;
    width = ((Layout *)width)->column;
    int count = work->store.bigNameCount;
    unsigned offset = (unsigned)width * count + index * 3;
    u8 *result = offset + work->store.bigNameData;
    return result;
}
