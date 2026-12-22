#include "wwdiy/makermatic.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_system.h"

extern unsigned char gSound[];   /* probably the menu music player */

/* Press handler of the import button: fades out into the shop
 * (MAKERMATIC_CB_OPEN_SHOP) and fades the music. */
void PressMakerSlotImport(MakerMatic *scene, MakerMaticSprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
    MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_SHOP);
    StopMusic(gSound, MAKERMATIC_MUSIC_FADE_FRAMES);
}
