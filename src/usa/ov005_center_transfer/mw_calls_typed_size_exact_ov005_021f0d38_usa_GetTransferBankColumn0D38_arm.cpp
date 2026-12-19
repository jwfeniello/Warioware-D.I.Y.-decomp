/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetThemeFileNumber ov005_021f0d38_usa_GetTransferBankColumn0D38
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x104];
    u8 column[1];
};

/* The file number of game `index` of a theme (the 7 of "TB005_007"). */
extern "C" u8 *GetThemeFileNumber(CenterScene *scene, int theme, int index) {
    CenterWork *work = gCenterWork;
    u8 *width = 0;
    width = ((Layout *)width)->column;
    index = (unsigned)width * work->store.themeItemCounts[theme] + index;
    return work->store.themeData[theme] + index;
}
