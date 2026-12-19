/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetWeeklySortKey ov005_021f096c_usa_angr
/* NAMES END */
#include "wwdiy/center.h"
extern CenterWork *gCenterWork;

/* The width of the columns before this one, read as a member's address: the
 * compiler then keeps it as a constant of its own. */
typedef struct KeyColumn { char before[0x100]; int column; } KeyColumn;

/* The sort key (4 words) of weekly game `index`; the column is aligned to
 * 4 bytes. */
unsigned int GetWeeklySortKey(CenterScene *scene, unsigned int index)
{
    CenterWork *work = gCenterWork;
    KeyColumn *layout = 0;
    unsigned int key;
    key = (unsigned int)&layout->column;
    index = key * work->store.weeklyCount + index * 16;
    key = (unsigned int)work->store.weeklyData + index;
    if (key & 3)
        key += (4 - key) & 3;
    return key;
}
