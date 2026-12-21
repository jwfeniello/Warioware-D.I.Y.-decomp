#include "wwdiy/center.h"
extern SceneCallback gCenterSteps2[];
extern SceneCallback gCenterStepRequestCrateSlotRecord;
extern int gMessageBank;
char * GetMessageString(int *, int);
void * ShowCarriers(CenterScene *, unsigned int);
void StartDelivery(CenterScene *, int, signed char, signed char);
void ShowWindowText(CenterScene *, char *, void *, void *);

/* "Ship {11} to the Storage Crate?" was confirmed: "Shipping product to
 * Storage Crate... Please wait." (0x07003f) while it is packed and uploaded;
 * the top screen shows the delivery. */
void StartCrateShip(CenterScene *scene) {
    extern void ShowPromptPlain(CenterScene *, void *, SceneCallback);
    extern void StartWifiStep(CenterScene *, SceneCallback);
    SceneCallback onOpen;

    void *window;

    StartWifiStep(scene, gCenterStepRequestCrateSlotRecord);
    window = ShowCarriers(scene, 5U);
    ShowWindowText(scene, GetMessageString(&gMessageBank, CENTER_MESSAGE(0x3F)), window,
                           &scene->baseWindow1);
    onOpen = gCenterSteps2[CENTER_STEP_FINISH_CRATE_SHIP - 512];
    onOpen.adjust = onOpen.adjust - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, window, onOpen);
    StartDelivery(scene, 3, 0, 0);
}
