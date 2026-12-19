/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStoreSortWindow ov005_021f5544_usa_ShowTransferRecordMessage
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define ShowPromptPair target_0203812c
#define SetPromptLayout target_02038880
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[];
extern u8 gMessageBank[];
int GetMessageString(void *, int);
void SetControlVisibility(void *, int),
    ShowPromptPair(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                   SceneCallback, SceneCallback),
    SetPromptLayout(CenterScene *, int x, int y, int width, int height, int textX, int textY,
                    int textWidth, int textHeight, void *frame, int message, int firstTile, int,
                    int, int, int openSound, int closeSound);
}

/* Opens the sorting window with the title `message` and the buttons OK
 * (`ok`) and cancel over the store's shelves. */
extern "C" void OpenStoreSortWindow(CenterScene *scene, int message, SceneCallback ok) {
    SetPromptLayout(scene, 4, 4, 24, 15, 5, 5, 22, 13, &scene->baseWindow1,
                    GetMessageString(gMessageBank, message), 256, 4, 0, 2, MENU_PROMPT_OPEN_SOUND,
                    MENU_PROMPT_CLOSE_SOUND);
    SceneCallback cancel = gCenterSteps[CENTER_STEP_ENABLE_STORE_SHELF_BUTTONS_2];
    cancel.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptPair(scene, &scene->sortList, ok, cancel, gNoCallback, gNoCallback);
    SetControlVisibility(&scene->sortRowList, 0);
}
