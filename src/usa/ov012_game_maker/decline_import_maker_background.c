typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_display.h"

extern SceneCallback gMakerCallbacks[];

/* Second button of "Import the background from <game>?": fades the screen
 * out, then MAKER_CB_PICK_OTHER_SOURCE opens scene 4 again to choose
 * another game. */
void DeclineImportMakerBackground(MicrogameMaker *scene) {
    StartDisplayFade(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    {
        SceneCallback done = gMakerCallbacks[MAKER_CB_PICK_OTHER_SOURCE];
        done.adjust -= SCENE_CALLBACK_ADJUST;
        scene->fade.done = done;
    }
}
