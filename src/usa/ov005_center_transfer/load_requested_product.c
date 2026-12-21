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
