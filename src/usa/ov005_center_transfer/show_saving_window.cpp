#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps2[];
extern unsigned char target_0219f010[];     /* system state; 0xD3: the power button waits, probably */
void ShowPromptPlain(CenterScene *, MenuPromptSprite *, SceneCallback onClose);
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
