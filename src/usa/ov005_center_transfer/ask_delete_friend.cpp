#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gCenterSteps[], gNoCallback;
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
