#include "wwdiy/center.h"
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern CenterCrateSlot * GetOpenCrateSlot();

/* Callback of the storage service: the time the server gave the file just
 * shipped. */
void ReadCrateItemTime(int count, CenterField **records, CenterScene *scene)
{
    CenterCrateSlot *record;

    if (count != 1) {
        return;
    }
    if ((*records)->type == CENTER_FIELD_DATE) {
        record = GetOpenCrateSlot((int)scene, gCenterCrateKind, gCenterCrateSlot);
        record->createTime = (*records)->number;
        return;
    }
    return;
}
