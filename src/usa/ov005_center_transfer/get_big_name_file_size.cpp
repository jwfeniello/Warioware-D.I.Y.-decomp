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
    ColumnLayout *none = 0;
    int offset = (int)none->column;
    offset = offset * *(volatile int *)&work->store.bigNameCount;
    offset += index * 4;
    u8 *result = work->store.bigNameData + offset;
    if ((unsigned)result & 3)
        result += (4 - (unsigned)result) & 3;
    return result;
}
