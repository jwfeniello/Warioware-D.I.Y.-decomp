/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishShelfTabChange ov005_021e67b0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define WaitForRequestAnswer ov005_021e7400_usa_m2c_consensus_sweep_sp2p4_aggregate
#define WaitForRequestedProduct ov005_021e7684_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gSaveManager target_021a2d24
#define gSaveWorkBuffer target_021a5d24
#define UpdateSaveLoad target_0202c054
#define ResumeExchangeShelf target_021e6860
#define gNoCallback target_020bfc00
#define ReadPartnerCommand target_021e5a34
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kShowRequestedProduct gCenterSteps[491]  /* 021e76d0 */
extern int gSaveManager;
extern int gSaveWorkBuffer;
int UpdateSaveLoad(void *manager, int *buffer);
void ResumeExchangeShelf(CenterScene *scene);

/* The other tab is shown; with a DS partner his commands are watched
 * again. */
void FinishShelfTabChange(CenterScene *scene) {
    scene->fade.engines = GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE;
    scene->fade.done = gNoCallback;
    if (scene->connection != CENTER_CONNECTION_DS) {
        return;
    }
    ResumeExchangeShelf(scene);
}

/* Step after a request: the partner's yes or no closes the window
 * "Waiting for reply..."; HandleRequestAnswer reads it again. */
void WaitForRequestAnswer(CenterScene *scene) {
    unsigned char command;

    command = ReadPartnerCommand(scene->link, 0);
    if ((command != CENTER_LINK_YES) && (command != CENTER_LINK_NO)) {
        return;
    }
    scene->requestStep = gNoCallback;
}

/* Step of the one who is asked: waits for the loader to read the product
 * the partner wants. */
void WaitForRequestedProduct(CenterScene *scene) {
    if (UpdateSaveLoad(&gSaveManager, &gSaveWorkBuffer) == 0) {
        return;
    }
    scene->saveIdle = 1;
    scene->requestStep = kShowRequestedProduct;
}
