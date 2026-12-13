/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMakerShipping ov012_021e6830_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define StopSongPreview target_021e2acc
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern u8 target_020ca010[];       /* the sound system, probably */
extern SceneCallback gMakerCallbacks[];
extern void ResetMenuSoundState(void *sound, s32 frames);
extern void ShowControlWithParams(void *control, s32 direction, s32 frames, s32, s32);
extern void StopSongPreview(MicrogameMaker *scene, MakerWidget *button);

/* First button of "Ship it?": fades the screen out (MAKER_CB_SHIP opens
 * the shipping scene at the end), stops the song preview and fades the
 * music out. */
void StartMakerShipping(MicrogameMaker *scene) {
    SceneCallback done;
    ShowControlWithParams(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
    done = gMakerCallbacks[MAKER_CB_SHIP];
    done.adjust -= SCENE_CALLBACK_ADJUST;
    scene->fade.done = done;
    StopSongPreview(scene, 0);
    ResetMenuSoundState(target_020ca010, MAKER_MUSIC_FADE_FRAMES);
}
