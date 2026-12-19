/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepDeliveryRight ov005_021fb6bc_usa_m2c
#define StepDeliveryLeft ov005_021fb6ac_usa_m2c
#define SetUpDeliveryStep ov005_021fb384_usa_m2c
#define IsBoardOnPaper ov005_021fbc44_usa_m2c
#define CanRunStep ov005_021fc1d8_usa_m2c
#define StepDelivery target_021fb390
/* NAMES END */
#include "wwdiy/center_exchange.h"

 target_021fb0bc();                    /* SetUpDelivery */
 StepDelivery();

/* Step of a delivery whose carrier walks to the right. */
void StepDeliveryRight(CenterScene *scene) {
    StepDelivery(scene, 0);
}

/* Step of a delivery whose carrier walks to the left. */
void StepDeliveryLeft(CenterScene *scene) {
    StepDelivery(scene, 1);
}

/* Runs SetUpDelivery when the screen has faded out. */
void SetUpDeliveryStep(void) {
    target_021fb0bc();
}

/* Whether the page lies on a paper of its own over the board (layouts 2 and
 * 4-7): the board then stays while the pages change. */
int IsBoardOnPaper(CenterScene *scene) {
    int layout;
    int onPaper;

    layout = scene->layout;
    onPaper = 1;
    if (layout == CENTER_LAYOUT_MENU) {
        return 1;
    }
    if ((unsigned int) (layout - CENTER_LAYOUT_PAPER0) > 3U) {
        onPaper = 0;
    }
    return onPaper;
}

/* Every step calls this first: notes that the step ran this frame, and
 * returns 0 while a change of page is waiting, when steps do nothing. */
int CanRunStep(CenterScene *scene) {
    int mayRun;

    mayRun = 1;
    scene->stepRan = 1;
    if (scene->nextPage.function != 0) {
        mayRun = 0;
    }
    return mayRun;
}
