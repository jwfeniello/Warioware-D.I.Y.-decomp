/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskDeleteFriend ov005_021f7ff0_usa_SetupScenePrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowWindowText target_021fcb2c
#define ShowPromptChoice2 target_02038290
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *);
void ShowPromptChoice2(CenterScene *, int, SceneCallback first, SceneCallback second,
                       SceneCallback, SceneCallback, SceneCallback);
}

/* The Delete button of the friend roster: "Delete this friend code? Warning:
 * Deleted data cannot be recovered!" Yes deletes the friend. */
extern "C" void AskDeleteFriend(CenterScene *scene) {
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x72)),
                         &scene->control28610, &scene->baseWindow1);
  SceneCallback onYes;
  onYes = gCenterSteps[151] /* DeleteFriend */;
  onYes.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(scene, 0, onYes, gNoCallback, gNoCallback, gNoCallback, gNoCallback);
}
