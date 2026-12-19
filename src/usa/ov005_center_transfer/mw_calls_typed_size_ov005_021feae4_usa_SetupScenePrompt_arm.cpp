/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRefusedByPartner ov005_021feae4_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define StartLinkStep target_021fc26c
#define ShowWindowText target_021fcb2c
#define WatchLink target_021fff34
#define ShowPromptSingleA target_02038514
#define ShowRefusedByPartner_data_022050d0 target_022050d0
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep38DoNothing ShowRefusedByPartner_data_022050d0
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern Callback gStep38DoNothing;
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

/* The partner refused: refusedText, e.g. "{0} refused to exchange catalogs.
 * I'm sure it's nothing personal...", then back to the search. */
extern "C" void ShowRefusedByPartner(CenterScene *scene) {
  StartLinkStep(scene, gStep38DoNothing);
  WatchLink(scene, 1, 0, gCenterSteps[10] /* RestartPartnerSearch */);
  SetMessageArg(&scene->textBuffer, 0, (int)scene->partnerName);
  ExpandTextMarkers(&scene->textBuffer,
                  GetMessageString(gMessageBank, scene->refusedText));
  ShowWindowText(scene, (int)scene->textBuffer.text, &scene->control28610,
                  &scene->baseWindow1);
  SceneCallback onOk;
  onOk = gCenterSteps[36] /* RestartPartnerSearch */;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
}
