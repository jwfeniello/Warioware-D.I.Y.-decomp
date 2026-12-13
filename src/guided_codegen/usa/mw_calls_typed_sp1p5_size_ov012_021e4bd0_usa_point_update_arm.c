/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveMakerObjectImport ov012_021e4bd0_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gMakerCallbacks[];
void ShowControlWithParams(void *control, s32 direction, s32 frames, s32, s32);
void ActivateButtonAndPlaySound(void *scene, void *button, s32, s32, s32);

/* The import picker's back button: fades the screen out, then
 * MAKER_CB_PICK_OTHER_SOURCE_B opens scene 4 again to choose another game. */
void LeaveMakerObjectImport(MicrogameMaker *scene, MakerWidget *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    ShowControlWithParams(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    {
        SceneCallback done = gMakerCallbacks[MAKER_CB_PICK_OTHER_SOURCE_B];
        done.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = done;
    }
}
