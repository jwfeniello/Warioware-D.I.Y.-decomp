typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"

extern SceneCallback gMakerCallbacks[];

/* The import picker's back button: fades the screen out, then
 * MAKER_CB_PICK_OTHER_SOURCE_B opens scene 4 again to choose another game. */
void LeaveMakerObjectImport(MicrogameMaker *scene, MakerWidget *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartDisplayFade(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    {
        SceneCallback done = gMakerCallbacks[MAKER_CB_PICK_OTHER_SOURCE_B];
        done.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = done;
    }
}
