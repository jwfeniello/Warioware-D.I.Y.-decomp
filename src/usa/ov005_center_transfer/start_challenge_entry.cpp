#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gNoCallback, gCenterSteps[], gCenterStepPackChallengeGame;
extern u8 gMessageBank[];
int GetMessageString(void *, int);
int CanEnterChallenge(CenterScene *), GetLoadedTitle(CenterScene *, int kind);
void *ShowCarriers(CenterScene *, int);
void StartWifiStep(CenterScene *, SceneCallback request),
    SetMessageArg(void *, int, int), ExpandTextMarkers(void *, int),
    ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptPlain(CenterScene *, void *window, SceneCallback onOpen),
    ShowPromptSingleA(CenterScene *, SceneCallback, SceneCallback),
    StartDelivery(CenterScene *, int route, int, int);
}

/* The entry was confirmed: "Shipping {11} to Nintendo... Please wait."
 * (0x07007f) while it is packed and sent; or "The challenge entry period
 * for this theme has finished!" (0x070082) when time ran out meanwhile. */
extern "C" void StartChallengeEntry(CenterScene *scene) {
    if (!CanEnterChallenge(scene)) {
        ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x82)),
                               &scene->control28610, &scene->baseWindow2);
        SceneCallback onClose = gCenterSteps[CENTER_STEP_CLOSE_SHELF_AFTER_ENTRY_2];
        onClose.adjust -= SCENE_CALLBACK_ADJUST;
        ShowPromptSingleA(scene, onClose, gNoCallback);
    } else {
        StartWifiStep(scene, gCenterStepPackChallengeGame);
        SetMessageArg(&scene->textBuffer, 11, GetLoadedTitle(scene, scene->previewKind));
        void *window = ShowCarriers(scene, 5);
        ExpandTextMarkers(&scene->textBuffer, GetMessageString(gMessageBank, CENTER_MESSAGE(0x7F)));
        ShowWindowText(scene, (int)scene->textBuffer.text, window, &scene->baseWindow1);
        SceneCallback onOpen = gCenterSteps[CENTER_STEP_FINISH_CHALLENGE_ENTRY];
        onOpen.adjust -= SCENE_CALLBACK_ADJUST;
        ShowPromptPlain(scene, window, onOpen);
        StartDelivery(scene, 4, 0, 0);
    }
}
