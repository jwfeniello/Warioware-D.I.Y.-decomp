/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressPartnerOk ov005_021fd874_usa_OpenTransferSessionPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define IsInStore target_021ea9f4
#define ShowWindowText target_021fcb2c
#define gNoCallback target_020bfc00
#define gMpMgr target_021a2b34
#define PlaySoundEffect target_02005ba4
#define SetSignalShown target_02201bec
#define RequestChannelTransition target_0201def8
#define ConnectToChosenParent target_0201e050
#define StopWatchingLink target_021fff00
#define WatchLink target_021fff34
#define ShowPromptSingleB target_02038600
#define ShowPromptPlain target_020386ec
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern unsigned char gMessageBank[];
extern MpMgr *gMpMgr;
int GetMessageString(unsigned char *, int);
int IsInStore(CenterScene *);
void PlaySoundEffect(unsigned char *, int), SetSignalShown(CenterScene *, int, int),
    RequestChannelTransition(MpMgr *),                 /* stops searching */
    ConnectToChosenParent(MpMgr *), StopWatchingLink(CenterScene *),
    WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    ShowWindowText(CenterScene *, int text, void *, BgLayer *),
    ShowPromptSingleB(CenterScene *, SceneCallback onCancel, SceneCallback),
    ShowPromptPlain(CenterScene *, MenuSprite *, SceneCallback onClose);
}
#define SOUND_WAITING 38

/* OK in the partner search. "Be the Host": stops searching and waits for a
 * player with "Searching for someone to connect with..." and a Cancel button.
 * With a host selected: joins it, behind "Please wait!". */
extern "C" void PressPartnerOk(CenterScene *scene) {
  MpMgr *session = gMpMgr;
  PlaySoundEffect(scene->soundA, SOUND_WAITING);
  SetSignalShown(scene, 1, 0);
  if (scene->isHost) {
    RequestChannelTransition(session);
    WatchLink(scene, 1, 0, gCenterSteps[193] /* StartPartnerSearch */);
    scene->requestStep = gCenterSteps[195] /* HostWaitForPartner */;
    scene->timer = 0;
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x4e)), &scene->control28610,
                    &scene->baseWindow1);
    SceneCallback onCancel = gCenterSteps[196] /* RestartPartnerSearch */;
    onCancel.adjust -= SCENE_CALLBACK_ADJUST;
    ShowPromptSingleB(scene, onCancel, gNoCallback);
  } else {
    StopWatchingLink(scene);
    ConnectToChosenParent(session);
    scene->requestStep = gCenterSteps[199] /* JoinHost */;
    scene->timer = 0;
    MenuSprite *box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
    ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x93)), box,
                    &scene->baseWindow1);
    SceneCallback onClose = gCenterSteps[201] /* RestartPartnerSearch */;
    onClose.adjust -= SCENE_CALLBACK_ADJUST;
    SceneCallback *const closing = &onClose;
    box = IsInStore(scene) ? &scene->movingBoxB : &scene->movingBox;
    ShowPromptPlain(scene, box, *closing);
  }
}
