/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCrateReceive ov005_021ee820_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowCarriers target_021fc8ec
#define ShowPromptPlain target_020386ec
#define StartWifiStep target_021fc350
#define ShowWindowText target_021fcb2c
/* NAMES END */
#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepRequestCrateDownload;
extern int gMessageBank;
char * GetMessageString();
void * ShowCarriers();
void ShowPromptPlain();
void StartWifiStep();
void ShowWindowText();

/* "Receive {11}?" was confirmed: "Receiving product... Please wait."
 * (0x07003e) while it downloads. */
void StartCrateReceive(CenterScene *scene) {
    SceneCallback onOpen;

    void *window;

    StartWifiStep(scene, gCenterStepRequestCrateDownload);
    window = ShowCarriers(scene, 0xBU);
    ShowWindowText(scene, GetMessageString(&gMessageBank, CENTER_MESSAGE(0x3E)), window,
                           &scene->baseWindow1);
    onOpen.function = gCenterSteps[CENTER_STEP_FINISH_CRATE_RECEIVE].function;
    onOpen.adjust = gCenterSteps[CENTER_STEP_FINISH_CRATE_RECEIVE].adjust - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, window, onOpen);
}
