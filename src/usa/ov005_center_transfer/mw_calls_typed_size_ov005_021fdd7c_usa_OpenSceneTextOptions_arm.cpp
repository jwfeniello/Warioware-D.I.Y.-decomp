/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HostAskPartner ov005_021fdd7c_usa_OpenSceneTextOptions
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
#define HostAskPartner_data_02205640 target_02205640
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep212WatchPartnerRefusal HostAskPartner_data_02205640
extern "C" {
extern SceneCallback gCenterSteps[], gStep212WatchPartnerRefusal, gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void StartLinkStep(CenterScene *, SceneCallback),
    WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost),
    ShowHint(CenterScene *, int, int), SetMessageArg(MenuTextBuffer *, int, int),
    ExpandTextMarkers(MenuTextBuffer *, int), ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptChoice2(CenterScene *, MenuWidget *, SceneCallback first, SceneCallback second, SceneCallback,
                      SceneCallback, SceneCallback),
    ListenForCommand(CenterLink *);     /* waits for the partner's command */
}

/* Host: a player has joined. "Great! Looks like you've got a partner!" and
 * the search's question with the partner's name, e.g. "Exchange catalogs with
 * {0}?". The partner can refuse in the meantime (WatchPartnerRefusal). */
extern "C" void HostAskPartner(CenterScene *scene) {
  SceneCallback onYes, onNo;
  StartLinkStep(scene, gStep212WatchPartnerRefusal);
  WatchLink(scene, 1, 1, gCenterSteps[289] /* CancelPartnerSearch */);
  ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0xf)), 0);
  SetMessageArg(&scene->textBuffer, 0, (int)scene->partnerName);
  ExpandTextMarkers(&scene->textBuffer,
                  GetMessageString(gMessageBank, scene->askText));
  ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610, &scene->baseWindow1);
  onNo = gCenterSteps[400] /* RefusePartner */;
  onNo.adjust -= SCENE_CALLBACK_ADJUST;
  onYes = gCenterSteps[370] /* AcceptPartner */;
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, &scene->control28610, onYes, onNo, gNoCallback,
                  gNoCallback, gNoCallback);
  ListenForCommand(scene->link);
}
