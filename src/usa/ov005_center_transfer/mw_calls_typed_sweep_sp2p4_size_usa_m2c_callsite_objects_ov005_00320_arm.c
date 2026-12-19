/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckCrateItem ov005_021ee9ec_usa_m2c_callsite_objects_sweep_sp2p4_both_s
#define gNoCallback target_020bfc00
#define IsReceivedCreationValid target_022013c0
#define GetReceiveBuffer target_02202904_a4
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gNoCallback;
extern int gCenterCrateKind;
extern int gCenterCrateHeaders;
extern int gCenterCrateSlot;
extern CenterWork *gCenterWork;
int IsReceivedCreationValid();
void *  GetReceiveBuffer(void *, void **, int *, int);
void MI_CpuCopy8();

/* Last request step of receiving: puts the crate's header on the product
 * (its own has the maker's counts) and checks the checksums; a bad product
 * sets CenterWork.failed. */
void CheckCrateItem(CenterScene *scene) {
    int kindHeaders;
    void *header;

    kindHeaders = gCenterCrateHeaders + (gCenterCrateKind << 9);
    header = kindHeaders + (gCenterCrateSlot << 8);
    MI_CpuCopy8(header, (unsigned int) GetReceiveBuffer(scene, (void **)gCenterCrateKind, 0, kindHeaders), 0x100U);
    if (scene->transferSize == 0) {
        gCenterWork->failed = 1;
    } else if (IsReceivedCreationValid(scene, gCenterCrateKind) == 0) {
        gCenterWork->failed = 1;
    }
    scene->requestStep = gNoCallback;
}
