/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallReleaseSceneResources_021e18f4 ov012_021dfd40_usa_m2c
#define FadeInScreen_021e0028 ov012_021e0028_usa_m2c
#define FadeOutScreen_021e0000 ov012_021e0000_usa_m2c
#define PressMakerQuitButton ov012_021e1abc_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ReleaseMakerResources target_021e18f4
#define AskQuitMaker target_021e61e0
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_maker.h"

 MoveWidgetToAbsolutePositionAlt();
 ActivateButtonAndPlaySound();
 ReleaseMakerResources();
 AskQuitMaker();

/* Calls ReleaseMakerResources on the scene. */
void CallReleaseSceneResources_021e18f4(MicrogameMaker *scene) {
    ReleaseMakerResources(scene);
}

/* Moves the fade list back to (0, 0) over 8 frames. */
void FadeInScreen_021e0028(MicrogameMaker *scene) {
    MoveWidgetToAbsolutePositionAlt(&scene->fadeList, 0, 0, 8, 4);
}

/* Moves the fade list 32 pixels up over 8 frames. */
void FadeOutScreen_021e0000(MicrogameMaker *scene) {
    MoveWidgetToAbsolutePositionAlt(&scene->fadeList, 0, -0x20, 8, 4);
}

/* Press handler: plays the button's press, then AskQuitMaker. */
void PressMakerQuitButton(MicrogameMaker *scene, MakerWidget *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    AskQuitMaker(scene);
}
