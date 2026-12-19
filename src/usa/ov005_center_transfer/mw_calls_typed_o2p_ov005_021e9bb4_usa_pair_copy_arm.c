/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendWiiSize ov005_021e9bb4_usa_pair_copy
#define AreHandlesDoneB target_021ffa80
#define SendToPartner target_021ff5e0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kSendWiiProduct gCenterSteps[403]  /* 021e9c50 */

/* Step, shipping: the Wii knows the kind; tells it how many bytes such a
 * product takes there. */
void SendWiiSize(CenterScene *scene) {
    unsigned int kind;

    if (AreHandlesDoneB(scene, 1, 0, 0) == 0) {
        return;
    }
    scene->productSpace = 0;
    kind = scene->productKind;
    switch (kind) {
    case SAVE_KIND_COMIC:
        scene->productSpace = 0x3800;
        break;
    case SAVE_KIND_GAME:
        scene->productSpace = 0x10000;
        break;
    case SAVE_KIND_RECORD:
        scene->productSpace = 0x2000;
        break;
    }
    SendToPartner(scene, 0, &scene->productSpace, 4);
    scene->requestStep = kSendWiiProduct;
}
