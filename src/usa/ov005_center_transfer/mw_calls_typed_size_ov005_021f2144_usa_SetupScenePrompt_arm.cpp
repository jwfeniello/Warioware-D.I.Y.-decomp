/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressEnterGame ov005_021f2144_usa_SetupScenePrompt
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
int GetLoadedTitle(CenterScene *, int kind);
void ShowPromptChoice2(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                       SceneCallback, SceneCallback, SceneCallback);
}

/* OK on the shelf opened from the challenge: "Enter {11} in the design
 * challenge?" (0x070086). */
extern "C" void PressEnterGame(CenterScene *scene) {
    SetMessageArg(&scene->textBuffer, 11, GetLoadedTitle(scene, scene->previewKind));
    ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x86)));
    ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                           &scene->baseWindow1);
    SceneCallback yes;
    yes = gCenterSteps[CENTER_STEP_START_CHALLENGE_ENTRY];
    yes.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptChoice2(scene, &scene->control28610, yes, gNoCallback, gNoCallback, gNoCallback,
                      gNoCallback);
    scene->timer = 0;
}
