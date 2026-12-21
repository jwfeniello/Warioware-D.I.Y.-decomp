#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[];
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void ExpandTextMarkers(void *, int);
void SetMessageArg(void *, int, int);
char *GetSelectedStoreGameTitle(CenterScene *);
void ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptChoice2(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                      SceneCallback, SceneCallback, SceneCallback);
}

/* "Receive" on the store's shelves: "Receive {11}?" (0x070080). */
extern "C" void PressStoreReceive(CenterScene *scene) {
    char *title = GetSelectedStoreGameTitle(scene);
    if (title != 0) {
        SetMessageArg(&scene->textBuffer, 11, (int)title);
        ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x80)));
        ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                               &scene->baseWindow1);
        SceneCallback yes;
        yes = gCenterSteps[CENTER_STEP_START_STORE_RECEIVE];
        yes.adjust -= SCENE_CALLBACK_ADJUST;
        ShowPromptChoice2(scene, &scene->control28610, yes, gNoCallback, gNoCallback, gNoCallback,
                          gNoCallback);
    }
}
