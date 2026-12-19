/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsStoreListScrolling ov005_021f2d08_usa_IsTransferRecordScrolling
/* NAMES END */
#include "wwdiy/center.h"
extern "C" CenterWork *gCenterWork;

/* Is the store's list scrolling by itself (not being dragged)? */
extern "C" int IsStoreListScrolling(CenterScene *scene) {
    int result = 0;
    CenterWork *work = gCenterWork;
    int scrolling = 1;
    if (work->store.toRow == work->store.fromRow && !work->store.scrollFrame)
        scrolling = 0;
    if (scrolling && !work->store.dragX)
        result = 1;
    return result;
}
