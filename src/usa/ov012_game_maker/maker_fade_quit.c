typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_maker.h"

 MoveDisplayObjectTo();
 ShowButtonStateAndPlaySound();
 ReleaseMakerResources();
 AskQuitMaker();

/* Calls ReleaseMakerResources on the scene. */
void CallReleaseSceneResources_021e18f4(MicrogameMaker *scene) {
    ReleaseMakerResources(scene);
}

/* Moves the fade list back to (0, 0) over 8 frames. */
void FadeInScreen_021e0028(MicrogameMaker *scene) {
    MoveDisplayObjectTo(&scene->fadeList, 0, 0, 8, 4);
}

/* Moves the fade list 32 pixels up over 8 frames. */
void FadeOutScreen_021e0000(MicrogameMaker *scene) {
    MoveDisplayObjectTo(&scene->fadeList, 0, -0x20, 8, 4);
}

/* Press handler: plays the button's press, then AskQuitMaker. */
void PressMakerQuitButton(MicrogameMaker *scene, MakerWidget *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    AskQuitMaker(scene);
}
