#include "wwdiy/center.h"
#include "wwdiy/decls/main_lib_nitro.h"
extern SceneCallback gNoCallback;
extern int gCenterCrateKind;
extern int gCenterCrateHeaders;
extern int gCenterCrateSlot;
extern CenterWork *gCenterWork;
int IsReceivedCreationValid();
void *  GetReceiveBuffer(void *, void **, int *, int);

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
