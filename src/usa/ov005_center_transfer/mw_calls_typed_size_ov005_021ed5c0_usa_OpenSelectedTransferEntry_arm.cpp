/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCrateShipOrReceive ov005_021ed5c0_usa_OpenSelectedTransferEntry
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetOpenCrateSlot target_021ed528
#define GetCrateItemTitle target_021ee154
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
#define StartCenterFadeOut target_0220276c
#define SetCenterStep target_021fc004
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[], gCenterStepOpenCrateShipShelf;
extern int gCenterCrateKind, gCenterCrateSlot;
extern u8 gMessageBank[];
int GetMessageString(void *, int);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
int GetCrateItemTitle(CenterScene *);
void SetMessageArg(void *, int, int), ExpandTextMarkers(void *, int),
    ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptChoice2(CenterScene *, void *window, SceneCallback onFirst, SceneCallback onSecond,
                      SceneCallback, SceneCallback, SceneCallback),
    StartCenterFadeOut(CenterScene *, SceneCallback done, int fast, int top, int bottom),
    SetCenterStep(CenterScene *, int, SceneCallback);
}

/* The buttons "Ship" and "Receive" of an open crate. On a product it asks
 * "Receive {11}?" (0x070041); on an empty slot (only in the player's own
 * crate) it opens the shelf to choose a product to ship. */
extern "C" void PressCrateShipOrReceive(CenterScene *scene) {
    if (GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot)->filled) {
        int title = GetCrateItemTitle(scene);
        if (title) {
            SetMessageArg(&scene->textBuffer, 11, title);
            ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x41)));
            ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                                   &scene->baseWindow1);
            SceneCallback yes = gCenterSteps[CENTER_STEP_START_CRATE_RECEIVE];
            yes.adjust -= SCENE_CALLBACK_ADJUST;
            ShowPromptChoice2(scene, &scene->control28610, yes, gNoCallback, gNoCallback,
                              gNoCallback, gNoCallback);
        }
    } else {
        StartCenterFadeOut(scene, gCenterStepOpenCrateShipShelf, 1, 0, 1);
        SetCenterStep(scene, 0, gNoCallback);
    }
}
