typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"

extern u8 gSound[];       /* the sound system, probably */
extern SceneCallback gMakerCallbacks[];
extern void StopSongPreview(MicrogameMaker *scene, MakerWidget *button);

/* First button of "Ship it?": fades the screen out (MAKER_CB_SHIP opens
 * the shipping scene at the end), stops the song preview and fades the
 * music out. */
void StartMakerShipping(MicrogameMaker *scene) {
    SceneCallback done;
    StartDisplayFade(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    done = gMakerCallbacks[MAKER_CB_SHIP];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = done;
    StopSongPreview(scene, 0);
    StopMusic(gSound, MAKER_MUSIC_FADE_FRAMES);
}
