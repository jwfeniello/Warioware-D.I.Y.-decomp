#include "wwdiy/center_exchange.h"
extern "C" {
extern SceneCallback gNoCallback;
extern unsigned char gMessageBank[];
int GetMessageString(unsigned char *, int);
void ShowWindowText(CenterScene *, int text, MenuWidget *, BgLayer *),
    ShowPromptSingleA(CenterScene *, SceneCallback onOk, SceneCallback),
    ClearWifiErrors(CenterScene *), StopSoundEffect(unsigned char *, int);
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
