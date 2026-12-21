#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[];
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void ExpandTextMarkers(void *, int);
void SetMessageArg(void *, int, int);
void ShowWindowText(CenterScene *, int text, void *window, void *frame);
char *GetLoadedTitle(CenterScene *, int kind);
void ShowPromptChoice2(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                       SceneCallback, SceneCallback, SceneCallback);
}

/* OK on the shelf: "Ship {11} to the Storage Crate?" (0x070043). */
extern "C" void PressShipToCrate(CenterScene *scene) {
    char *title = GetLoadedTitle(scene, scene->previewKind);
    if (title != 0) {
        SetMessageArg(&scene->textBuffer, 11, (int)title);
        ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x43)));
        ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                               &scene->baseWindow1);
        SceneCallback yes;
        yes = gCenterSteps[CENTER_STEP_START_CRATE_SHIP];
        yes.adjust -= SCENE_CALLBACK_ADJUST;
        ShowPromptChoice2(scene, &scene->control28610, yes, gNoCallback, gNoCallback, gNoCallback,
                          gNoCallback);
        scene->timer = 0;
    }
}
