/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartBioDownload ov005_021f3474_usa_coord_pairs
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowCarriers target_021fc8ec
#define PlaySoundEffect target_02005ba4
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec_a296093163
#define StartWifiStep target_021fc350_a3935904891
/* NAMES END */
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
