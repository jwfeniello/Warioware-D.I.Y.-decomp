/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartStoreShelfExit ov005_021f5de0_usa_OpenSelectedMenuPrompt
#define IsInStore target_021ea9f4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[];
extern u8 gMessageBank[];
int GetMessageString(void *, int);
int IsInStore(CenterScene *);
void ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptPlain(CenterScene *, void *window, SceneCallback done), PlaySoundEffect(void *, int),
    SetCenterStep(CenterScene *, int, SceneCallback);
}

/* Leaves the store's shelves: "Please wait!" (0x07007e) until the running
 * download is put away, then LeaveStoreShelf. */
extern "C" void StartStoreShelfExit(CenterScene *scene) {
    MenuSprite *window = (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox);
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x7E)), window,
                           &scene->baseWindow1);
    SceneCallback done = gCenterSteps[CENTER_STEP_LEAVE_STORE_SHELF];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    SceneCallback *pending = &done;
    ShowPromptPlain(scene, (IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox),
                    *pending);
    PlaySoundEffect(scene->soundA, 38);
    SceneCallback step = gCenterSteps[CENTER_STEP_WAIT_FOR_STORE_SHELF_EXIT];
    step.adjust -= SCENE_CALLBACK_ADJUST;
    SetCenterStep(scene, 1, step);
    scene->timer = 0;
}
