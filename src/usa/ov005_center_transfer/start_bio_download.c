#include "wwdiy/center.h"
extern SceneCallback gCenterSteps[];
extern SceneCallback gCenterStepStepBioRequest;
extern int gMessageBank;
char * GetMessageString(int *, int);
void * ShowCarriers(CenterScene *, unsigned int);
void PlaySoundEffect(void *, int);
void ShowWindowText(CenterScene *, char *, void *, void *);

/* "Big Name Bio": "Downloading Big Name Bio... Please wait." (0x070081).
 * The bio is in the game's own file, after the game. */
void StartBioDownload(CenterScene *scene) {
    extern void ShowPromptPlain(CenterScene *, void *, SceneCallback);
    extern void StartWifiStep(CenterScene *, SceneCallback);
    SceneCallback onOpen;

    void *window;

    StartWifiStep(scene, gCenterStepStepBioRequest);
    window = ShowCarriers(scene, 1U);
    ShowWindowText(scene, GetMessageString(&gMessageBank, CENTER_MESSAGE(0x81)), window,
                           &scene->baseWindow1);
    onOpen = gCenterSteps[CENTER_STEP_OPEN_BIO_PAGE];
    onOpen.adjust = onOpen.adjust - SCENE_CALLBACK_ADJUST;
    ShowPromptPlain(scene, window, onOpen);
    PlaySoundEffect(scene->soundA, 0x26);
}
