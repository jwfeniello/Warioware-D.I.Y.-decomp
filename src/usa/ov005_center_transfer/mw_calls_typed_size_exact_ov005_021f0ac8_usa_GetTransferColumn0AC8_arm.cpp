/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBigNameSortKey ov005_021f0ac8_usa_GetTransferColumn0AC8
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;
/* The width of the columns before this one, read as a member's address. */
struct ColumnLayout {
    u8 before[0x380];
    u8 column[1];
};
/* Where the code takes the list's address from: 0x8C80 - 0x8000. */
struct NearStore {
    u8 before[0x8C80 - 0x8000];
    u8 head[1];
};

/* The sort key of Big Name game `index`. A bug adds the index twice, so
 * only index 0 (the whole column) is right; nothing asks for another. */
extern "C" u8 *GetBigNameSortKey(CenterScene *scene, int index) {
    CenterWork *work = gCenterWork;
    ColumnLayout *layout = 0;
    unsigned offset = (unsigned)layout->column;
    offset *= work->store.bigNameCount;
    offset += index * 16;
    u8 *result = ((NearStore *)work)->head;
    result += 0x8000;
    result += offset;
    result += index * 16;
    if ((unsigned)result & 3)
        result += (4 - (unsigned)result) & 3;
    return result;
}
