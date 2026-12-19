/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSavingWindow ov005_02201700_usa_ShowMenuActionNotice
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowWindowText target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define IsInStore target_021ea9f4
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gCenterSteps2[];
extern unsigned char gMessageBank[];
extern unsigned char target_0219f010[];     /* system state; 0xD3: the power button waits, probably */
int GetMessageString(unsigned char *, int);
void ShowWindowText(CenterScene *, int text, MenuPromptSprite *, BgLayer *),
    ShowPromptPlain(CenterScene *, MenuPromptSprite *, SceneCallback onClose), PlaySoundEffect(unsigned char *, int);
int IsInStore(CenterScene *);
}
#define SAVE_IN_PROGRESS 0xd3

/* Opens the saving window (message 3) with its animation and sound; `next`
 * runs when it has closed, which it does when the animation has finished. */
extern "C" void ShowSavingWindow(CenterScene *scene, SceneCallback next) {
  MenuPromptSprite *window = IsInStore(scene) ? &scene->savingWindowB : &scene->savingWindow;
  ShowWindowText(scene, GetMessageString(gMessageBank, 3), window, &scene->baseWindow1);
  SceneCallback onClose = next;
  onClose.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptPlain(scene, window, onClose);
  SceneCallback done = CENTER_STEPS2(621) /* EndSavingWindow */;
  done.adjust -= SCENE_CALLBACK_ADJUST;
  window->sprite.done = done;
  PlaySoundEffect(scene->soundB, 88);
  target_0219f010[SAVE_IN_PROGRESS] = 1;
}
