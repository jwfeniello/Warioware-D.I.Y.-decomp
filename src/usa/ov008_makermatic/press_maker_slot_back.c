#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern unsigned char gSound[];   /* probably the menu music player */

/* Press handler of the slot screen's back button (probably): fades out in
 * 8 frames into the category screen (MAKERMATIC_CB_BACK_TO_CATEGORIES)
 * and fades the music. */
void PressMakerSlotBack(MakerMatic *scene, MakerMaticSprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 4, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 8, 1, 1);
    MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_BACK_TO_CATEGORIES);
    StopMusic(gSound, MAKERMATIC_MUSIC_FADE_FRAMES);
}
