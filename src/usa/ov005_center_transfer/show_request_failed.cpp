#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov005_center_transfer.h"
extern "C" {
extern SceneCallback gNoCallback;
void ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback),
    ClearWifiErrors(CenterScene *);
}

/* A request to Nintendo WFC failed without an error of the connection: "A
 * communication error occurred."; OK runs `onOk`. */
extern "C" void ShowRequestFailed(CenterScene *scene, SceneCallback onOk) {
  ShowWindowText(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x6c)), &scene->control28610,
                  &scene->baseWindow2);
  SceneCallback onPress = onOk;
  onPress.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptSingleA(scene, onPress, gNoCallback);
  ClearWifiErrors(scene);
  StopSoundEffect(scene->soundA, 15);
}
