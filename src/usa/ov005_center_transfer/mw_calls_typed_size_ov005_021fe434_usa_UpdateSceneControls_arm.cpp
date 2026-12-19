/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPartnerSearchFailed ov005_021fe434_usa_UpdateSceneControls
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define ClearLinkError target_021ff934
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps2[], gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *);
void ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback);
void ClearLinkError(CenterScene *);
}

/* Joining a host did not work: "Connection failed.", then back to the partner
 * search. */
extern "C" void ShowPartnerSearchFailed(CenterScene *scene) {
  ClearLinkError(scene);
  int text = GetMessageString(gMessageBank, CENTER_MESSAGE(0x45));
  ShowWindowText(scene, text, &scene->control28610, &scene->baseWindow2);
  SceneCallback onOk;
  onOk = CENTER_STEPS2(644) /* RestartPartnerSearch */;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
}
