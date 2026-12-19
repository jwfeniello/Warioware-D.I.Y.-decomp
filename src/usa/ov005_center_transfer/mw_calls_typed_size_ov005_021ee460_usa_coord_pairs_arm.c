/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCrateDelete ov005_021ee460_usa_coord_pairs
#define PlaySoundEffect target_02005ba4
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ShowPromptPlain target_020386ec
#define StartWifiStep target_021fc350
#define ShowWindowText target_021fcb2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetCrateItemTitle target_021ee154
#define ShowCarriers target_021fc8ec
/* NAMES END */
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
