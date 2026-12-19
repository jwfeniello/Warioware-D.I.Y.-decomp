/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowLinkError ov005_021ffddc_usa_ShowTransferErrorDialog
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowWindowText target_021fcb2c
#define ShowPromptSingleA target_02038514
#define CloseLink target_021ff514
#define StopSoundEffect target_02005bb0
#define StopDelivery target_021fb020
#define GetLinkErrorMessage target_021ff998
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback),
    CloseLink(CenterScene *, int), StopSoundEffect(unsigned char *, int),
    StopDelivery(CenterScene *);
int GetLinkErrorMessage(CenterScene *);
}

/* Shows the error of the wireless link, closes it, and stops the delivery on
 * the top screen. OK runs onLinkLost. */
extern "C" void ShowLinkError(CenterScene *scene) {
  int message = GetLinkErrorMessage(scene);
  if (message < 0)
    message = CENTER_MESSAGE(0x7b);
  ShowWindowText(scene, GetMessageString(gMessageBank, message), &scene->control28610,
                  &scene->baseWindow2);
  SceneCallback onOk = gCenterSteps[15] /* FinishLinkError */;
  onOk.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onOk, gNoCallback);
  CloseLink(scene, 1);
  StopSoundEffect(scene->soundA, 15);
  StopDelivery(scene);
  scene->linkErrorShown = 1;
}
