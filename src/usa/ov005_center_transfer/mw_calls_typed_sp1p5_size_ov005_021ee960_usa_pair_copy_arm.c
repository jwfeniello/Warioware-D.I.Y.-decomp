/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnpackCrateItem ov005_021ee960_usa_pair_copy
#define GetOpenCrateSlot target_021ed528
#define GetReceiveBody target_02202954
#define UnpackCreation target_022034c8
#define CopyPackedCreation target_02203508
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
extern int gCenterCrateSlot;
extern CenterCrateSlot *GetOpenCrateSlot();
extern int GetReceiveBody();
extern int UnpackCreation();
extern int CopyPackedCreation();

/* Request step: the download is complete; unpacks the product into the
 * second work buffer on a thread. A file of the full size was sent
 * unpacked and is only copied. */
void UnpackCrateItem(CenterScene *scene) {
    int size;
    int buffer;
    CenterCrateSlot *record;

    record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    size = 0;
    buffer = GetReceiveBody((int)scene, (void **)gCenterCrateKind, &size);
    if (record->fileSize == size) {
        CopyPackedCreation((unsigned int *)scene, buffer, size, 0);
    } else {
        UnpackCreation((unsigned int *)scene, buffer, size, 0);
    }
    { typedef struct { unsigned int x; unsigned int y; } Pair; *(Pair *)&scene->requestStep = *(const Pair *)&gCenterSteps2[CENTER_STEP_CHECK_CRATE_ITEM - 512]; }
}
