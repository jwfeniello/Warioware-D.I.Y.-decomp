#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[];
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void ExpandTextMarkers(void *, int);
void SetMessageArg(void *, int, int);
char *GetCrateItemTitle(CenterScene *);
void ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptChoice2(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                      SceneCallback, SceneCallback, SceneCallback);
}

/* "Delete" in the player's own crate: "Is it OK to delete {11} from your
 * Storage Crate?" (0x07003c). */
extern "C" void PressCrateDelete(CenterScene *scene) {
    char *title = GetCrateItemTitle(scene);
    SetMessageArg(&scene->textBuffer, 11, (int)title);
    ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x3C)));
    ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                           &scene->baseWindow1);
    SceneCallback yes;
    yes = gCenterSteps[CENTER_STEP_START_CRATE_DELETE];
    yes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, &scene->control28610, yes, gNoCallback, gNoCallback, gNoCallback,
                      gNoCallback);
}
