/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBigNameFileNumber ov005_021f0b54_usa_GetTransferColumn0B54
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x394];
    u8 column[8];
};

/* The file number of Big Name game `index` (the 5 of "FB005"). */
extern "C" u8 *GetBigNameFileNumber(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    u8 *width = 0;
    width = ((Layout *)width)->column;
    int count = work->store.bigNameCount;
    unsigned offset = (unsigned)width * count + index * 1;
    u8 *result = offset + work->store.bigNameData;
    return result;
}
