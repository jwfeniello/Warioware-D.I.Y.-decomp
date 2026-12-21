#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepStepStoreGameRequest;
extern int gMessageBank;
char * GetMessageString();
void * ShowCarriers();
void ShowPromptPlain();
void StartWifiStep();
void ShowWindowText();

/* "Receive {11}?" in the store was confirmed: "Receiving product... Please
 * wait." (0x07003e) while the game downloads. */
void StartStoreReceive(CenterScene *scene) {
    SceneCallback onOpen;

    void *window;

    StartWifiStep(scene, gCenterStepStepStoreGameRequest);
    window = ShowCarriers(scene, 0xBU);
    ShowWindowText(scene, GetMessageString(&gMessageBank, CENTER_MESSAGE(0x3E)), window,
                           &scene->baseWindow1);
    onOpen.function = gCenterSteps[CENTER_STEP_FINISH_STORE_RECEIVE].function;
    onOpen.adjust = gCenterSteps[CENTER_STEP_FINISH_STORE_RECEIVE].adjust - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, window, onOpen);
}
