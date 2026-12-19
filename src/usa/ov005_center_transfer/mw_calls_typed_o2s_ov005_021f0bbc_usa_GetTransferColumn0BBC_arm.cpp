/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBigNameLastDay ov005_021f0bbc_usa_GetTransferColumn0BBC
/* NAMES END */
#include "wwdiy/center.h"
extern "C" u8 *gCenterWork;        /* CenterWork *, as bytes */
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x398];
    u8 column[8];
};

/* The last day Big Name game `index` is on sale (year 2000: no limit). */
extern "C" u8 *GetBigNameLastDay(CenterScene *scene, int index) {
    u8 *work = gCenterWork;
    u8 *width = 0;
    width = ((Layout *)width)->column;
    int count = ((CenterWork *)work)->store.bigNameCount;
    int offset = (unsigned)width * count + index * 3; /* not used, keeps the code the same */
    u8 *result = &((CenterWork *)work)->store.bigNameData[(unsigned)width * count + index * 3];
    return result;
}
