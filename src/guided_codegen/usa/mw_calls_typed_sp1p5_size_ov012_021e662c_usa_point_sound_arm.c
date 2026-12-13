/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QuitMaker ov012_021e662c_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define GetStackEntryFromTop target_021e66a8
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern u8 target_020ca010[];       /* the sound system, probably */
extern SceneCallback gMakerCallbacks[];
extern void ResetMenuSoundState(void *sound, s32 frames);
extern void ShowControlWithParams(void *control, s32 direction, s32 frames, s32, s32);
/* The scene a hub was opened from, probably: entry `depth` of the scene
 * stack, counted from the top. */
extern s32 GetStackEntryFromTop(MicrogameMaker *scene, s32 depth);

/* Leaves the hub without saving: fades the screen out (MAKER_CB_QUIT runs
 * at the end) and the music too, unless the scene below is scene 3 (the
 * Super MakerMatic 21, which probably keeps playing it). */
void QuitMaker(MicrogameMaker *scene) {
    SceneCallback done;
    ShowControlWithParams(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    done = gMakerCallbacks[MAKER_CB_QUIT];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = done;
    if (GetStackEntryFromTop(scene, 0) == 3) return;
    ResetMenuSoundState(target_020ca010, MAKER_MUSIC_FADE_FRAMES);
}
