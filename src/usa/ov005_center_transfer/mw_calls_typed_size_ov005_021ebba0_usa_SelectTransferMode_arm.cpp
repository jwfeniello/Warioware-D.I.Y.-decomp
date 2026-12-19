/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenChosenCrates ov005_021ebba0_usa_SelectTransferMode
#define IsInStore target_021ea9f4
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define CopyFriendFlags target_021ffffc
#define FinishCrateCheck target_021ec0f0
#define StartWifiStep target_021fc350
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
extern SceneCallback gCenterSteps[], gCenterStepRefreshCrateFriends;
extern int gCenterCrateOwner, gCenterCrateKind, gCenterCrateSlot;
extern CenterWork *gCenterWork;
extern u8 gMessageBank[];
int GetMessageString(void *, int);
int IsInStore(CenterScene *);
void ShowWindowText(CenterScene *, int text, void *window, void *frame),
    ShowPromptPlain(CenterScene *, void *window, SceneCallback),
    PlaySoundEffect(void *, int),
    CopyFriendFlags(CenterScene *), FinishCrateCheck(CenterScene *),
    StartWifiStep(CenterScene *, SceneCallback);
}

/* OK on the choice between "These are your Crates" and "These are your
 * friends' Crates": goes on at once when the crates were looked up before,
 * else asks the server behind the window "Checking contents of the Storage
 * Crates... Please wait." (0x070047). */
extern "C" void OpenChosenCrates(CenterScene *scene) {
    int owner = gCenterCrateOwner;
    if (owner == CENTER_CRATE_OWN || owner == CENTER_CRATE_FRIEND) {
        scene->unknown25A0 = 0;
        owner = gCenterCrateOwner;
        gCenterCrateKind = 0;
        gCenterCrateSlot = 0;
        if ((owner == CENTER_CRATE_OWN && gCenterWork->ownCrateChecked) ||
            (owner == CENTER_CRATE_FRIEND && gCenterWork->friendCratesChecked)) {
            CopyFriendFlags(scene);
            FinishCrateCheck(scene);
        } else {
            StartWifiStep(scene, gCenterStepRefreshCrateFriends);
            MenuSprite *window = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
            ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x47)), window,
                                   &scene->baseWindow1);
            SceneCallback onOpen = gCenterSteps[CENTER_STEP_FINISH_CRATE_CHECK];
            onOpen.adjust -= SCENE_CALLBACK_ADJUST;
            SceneCallback *const next = &onOpen;
            window = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
            ShowPromptPlain(scene, window, *next);
            PlaySoundEffect(scene->soundA, 38);
        }
    }
}
