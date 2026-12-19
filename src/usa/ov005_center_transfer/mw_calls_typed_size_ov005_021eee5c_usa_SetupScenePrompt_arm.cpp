/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressShipToCrate ov005_021eee5c_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ShowWindowText target_021fcb2c
#define GetLoadedTitle target_02202524
#define ShowPromptChoice2 target_02038290
/* NAMES END */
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
