#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep42DoNothing ShowRefusedByPlayer_data_022050f0
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback gStep42DoNothing;
extern SceneCallback gCenterSteps[], gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void ExpandTextMarkers(MenuTextBuffer *, int);
void SetMessageArg(MenuTextBuffer *, int, int);
void StartLinkStep(CenterScene *, Callback);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *);
void WatchLink(CenterScene *, int watch, int needPartner, SceneCallback onLost);
void ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback);
}

/* This player refused the partner: refusingText, e.g. "You did not register
 * {0} to your friend roster.", then back to the search. */
extern "C" void ShowRefusedByPlayer(CenterScene *scene) {
  StartLinkStep(scene, gStep42DoNothing);
  WatchLink(scene, 1, 0, gCenterSteps[8] /* RestartPartnerSearch */);
  SetMessageArg(&scene->textBuffer, 0, (int)scene->partnerName);
  ExpandTextMarkers(&scene->textBuffer,
                  GetMessageString(gMessageBank, scene->refusingText));
  ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                  &scene->baseWindow1);
  SceneCallback onOk;
  onOk = gCenterSteps[40] /* RestartPartnerSearch */;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
}
