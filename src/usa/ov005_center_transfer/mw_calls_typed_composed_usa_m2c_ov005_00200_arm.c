/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveWiiProduct ov005_021e8d68_usa_m2c_composed
#define GetReceiveBuffer target_02202904
#define ReceiveFromPartner target_021ff694
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kCheckWiiProduct gCenterSteps2[127]  /* 021e8dcc */
int GetReceiveBuffer();

/* Step: receives the Wii's product into the transfer buffer. */
void ReceiveWiiProduct(CenterScene *scene) {
    struct {
        int size;
    } frame;                                   /* a struct: a plain int is placed differently */

    frame.size = 0;
    ReceiveFromPartner(scene, 0, (void *)GetReceiveBuffer(scene, scene->productKind, &frame.size), frame.size);
    scene->deliveryTotal = frame.size;
    scene->requestStep = kCheckWiiProduct;
}
