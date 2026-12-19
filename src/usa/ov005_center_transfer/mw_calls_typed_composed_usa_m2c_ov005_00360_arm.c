/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackCrateItem ov005_021ef0e0_usa_m2c_composed
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
#define PackCreation target_0220348c
#define GetSendBuffer target_0220298c
#define GetSendBody target_022029dc
/* NAMES END */
#include "wwdiy/center.h"
void SetCreationHeaderChecksum();
void SetCreationBodyChecksum();
void PackCreation();
extern SceneCallback gCenterSteps2[];
extern int gCenterCrateKind;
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
