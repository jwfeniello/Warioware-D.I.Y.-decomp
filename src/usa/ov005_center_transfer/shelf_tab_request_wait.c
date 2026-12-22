#include "wwdiy/center_calls.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kShowRequestedProduct gCenterSteps[491]  /* 021e76d0 */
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
