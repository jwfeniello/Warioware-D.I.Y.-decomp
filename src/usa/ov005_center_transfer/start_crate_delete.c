#include "wwdiy/center.h"
void PlaySoundEffect();
void ExpandTextMarkers();
void SetMessageArg();
void ShowPromptPlain();
void StartWifiStep();
void ShowWindowText();
extern unsigned char gMessageBank[];
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepRequestCrateDelete;
int GetMessageString();
int GetCrateItemTitle();
void * ShowCarriers();

/* "Delete" was confirmed: "Deleting {11} from your Storage Crate... Please
 * wait." (0x07003d) while the request runs. */
void StartCrateDelete(CenterScene *scene) {
    SceneCallback onOpen;

    void *window;

    StartWifiStep(scene, gCenterStepRequestCrateDelete);
    SetMessageArg(&scene->textBuffer, 0xB, GetCrateItemTitle(scene));
    window = ShowCarriers(scene, 1);
    ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x3D)));
    ShowWindowText(scene, scene->textBuffer.text, window, &scene->baseWindow1);
    onOpen = gCenterSteps[CENTER_STEP_FINISH_CRATE_DELETE];
    onOpen.adjust = onOpen.adjust - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, window, onOpen);
    PlaySoundEffect(scene->soundA, 0x26);
}
