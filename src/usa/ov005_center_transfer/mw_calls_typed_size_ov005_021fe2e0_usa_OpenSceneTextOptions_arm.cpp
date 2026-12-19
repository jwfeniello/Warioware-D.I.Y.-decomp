/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JoinAskPartner ov005_021fe2e0_usa_OpenSceneTextOptions
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StartLinkStep target_021fc26c
#define WatchLink target_021fff34
#define ShowHint target_021fc71c
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
#define ListenForCommand target_021e9e20
#define JoinAskPartner_data_02206060 target_02206060
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep536WatchPartnerRefusal JoinAskPartner_data_02206060
extern "C" {
extern SceneCallback gCenterSteps2[], gStep536WatchPartnerRefusal, gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void StartLinkStep(CenterScene *, SceneCallback),
    WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    ShowHint(CenterScene *, int, int), SetMessageArg(MenuTextBuffer *, int, int),
    ExpandTextMarkers(MenuTextBuffer *, int), ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptChoice2(CenterScene *, MenuWidget *, SceneCallback first, SceneCallback second, SceneCallback,
                      SceneCallback, SceneCallback),
    ListenForCommand(CenterLink *);
}

/* The same question for the player who joined (childAsks): a copy of the
 * host's, HostAskPartner, with callback entries of its own. */
extern "C" void JoinAskPartner(CenterScene *scene) {
  SceneCallback onYes, onNo;
  StartLinkStep(scene, gStep536WatchPartnerRefusal);
  WatchLink(scene, 1, 1, CENTER_STEPS2(576) /* CancelPartnerSearch */);
  ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0xf)), 0);
  SetMessageArg(&scene->textBuffer, 0, (int)scene->partnerName);
  ExpandTextMarkers(&scene->textBuffer,
                  GetMessageString(gMessageBank, scene->askText));
  ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
  onNo = CENTER_STEPS2(632) /* RefusePartner */;
  onNo.adjust -= SCENE_CALLBACK_ADJUST;
  onYes = CENTER_STEPS2(608) /* AcceptPartner */;
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, &scene->control28610, onYes, onNo, gNoCallback,
                  gNoCallback, gNoCallback);
  ListenForCommand(scene->link);
}
