/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRequestedProduct ov005_021e75dc_usa_m2c_callsite_size_composed
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define GetKindIndex target_0220247c_a2
#define StartCreationLoadFrom target_0202bef8
#define CheckReceiveStopped target_021fffd8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kWaitForRequestedProduct gCenterSteps[492]  /* 021e7684 */
extern int gSaveManager;
extern int gSaveWorkBuffer;
int GetKindIndex();
int StartCreationLoadFrom();

/* Step of the one who is asked: kind and slot of the product wanted have
 * come; loads it from the save. */
void LoadRequestedProduct(CenterScene *scene) {
    int slot;
    int saveKind;

    if ((CheckReceiveStopped(scene) == 0) && (scene->link->dataIn.recv.base.state == CENTER_LINK_DONE)) {
        scene->saveIdle = 0;
        slot = scene->productSlot;
        saveKind = GetKindIndex(scene->productKind, (int)((char *)scene + 0x2000));
        if (StartCreationLoadFrom(&gSaveManager, &gSaveWorkBuffer, saveKind, 0U, slot, &gSaveManager) == 0) {
            {
                CenterScene *state = scene;
                state->saveIdle = 1;
                state->linkFailed = 1;
            }
            return;
        }
        scene->requestStep = kWaitForRequestedProduct;
    }
}
