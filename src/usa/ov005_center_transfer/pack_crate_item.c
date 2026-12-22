#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
void SetCreationHeaderChecksum();
void SetCreationBodyChecksum();
void PackCreation();
extern SceneCallback gCenterSteps2[];
int GetSendBuffer();
int GetSendBody();

/* Request step: sets the checksums of the product to ship and starts packing
 * it into transferBuffer on a thread. */
void PackCrateItem(CenterScene *scene) {
    struct {
        int size;
    } frame;

    int product;

    product = GetSendBuffer(scene, gCenterCrateKind, 0);
    SetCreationHeaderChecksum();
    SetCreationBodyChecksum(product);
    frame.size = 0;
    PackCreation(scene, GetSendBody(scene, gCenterCrateKind, &frame.size), frame.size);
    scene->requestStep = gCenterSteps2[CENTER_STEP_UPLOAD_CRATE_ITEM - 512];
}
