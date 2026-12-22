typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"

extern u8 gSound[];       /* the sound system, probably */
extern SceneCallback gMakerCallbacks[];
/* The scene a hub was opened from, probably: entry `depth` of the scene
 * stack, counted from the top. */
extern s32 GetStackEntryFromTop(MicrogameMaker *scene, s32 depth);

/* Leaves the hub without saving: fades the screen out (MAKER_CB_QUIT runs
 * at the end) and the music too, unless the scene below is scene 3 (the
 * Super MakerMatic 21, which probably keeps playing it). */
void QuitMaker(MicrogameMaker *scene) {
    SceneCallback done;
    StartDisplayFade(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    done = gMakerCallbacks[MAKER_CB_QUIT];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = done;
    if (GetStackEntryFromTop(scene, 0) == 3) return;
    StopMusic(gSound, MAKER_MUSIC_FADE_FRAMES);
}
