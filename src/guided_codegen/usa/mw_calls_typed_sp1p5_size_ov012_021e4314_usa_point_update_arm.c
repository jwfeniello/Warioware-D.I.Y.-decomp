/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmMakerGameLength ov012_021e4314_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gMakerCallbacks[];
void SetAnimationActive(void *control, s32 active);
void RestartControlAnimation(void *control, s32 animation);
void SetEntryAnimation(void *control, s32 animation, s32 frame);
void ActivateButtonAndPlaySound(void *scene, void *button, s32, s32, s32);

/* The length picker's OK button (lengthWidgets[LENGTH_BUTTON_OK]): the
 * info tab's length item shows the length chosen, the cancel button's
 * animation stops, and the scene's control closes with input locked;
 * MAKER_CB_STORE_LENGTH then writes the length into the game. */
void ConfirmMakerGameLength(MicrogameMaker *scene, MakerWidget *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    SetEntryAnimation(&scene->infoWidgets[INFO_LENGTH], 0, scene->lengthChoice);
    SetAnimationActive(&scene->lengthWidgets[LENGTH_BUTTON_CANCEL], 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    scene->base.control.flags |= MAKER_LOCKED;
    RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_CLOSE);
    {
        SceneCallback done = gMakerCallbacks[MAKER_CB_STORE_LENGTH];
        done.adjust -= SCENE_CALLBACK_ADJUST;
        scene->base.control.done = done;
    }
}
