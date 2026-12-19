/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCrateShip ov005_021eef98_usa_coord_pairs
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowCarriers target_021fc8ec
#define StartDelivery target_021fae40
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec_a296093163
#define StartWifiStep target_021fc350_a3935904891
/* NAMES END */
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
