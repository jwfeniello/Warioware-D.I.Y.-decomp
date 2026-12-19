/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetThemeFileSize ov005_021f0cf0_usa_GetTransferBankColumn0CF0
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct Layout {
    u8 before[0x100];
    u8 column[1];
};

/* The file size of game `index` of a theme. */
extern "C" u8 *GetThemeFileSize(CenterScene *scene, int theme, int index) {
    Layout *layout = 0;
    CenterWork *work = gCenterWork;
    int width = (int)layout->column;
    int offset = width * work->store.themeItemCounts[theme];
    width = index * 4;
    int entry = width;
    offset += entry;
    return work->store.themeData[theme] + offset;
}
