/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerSlotImport ov008_021e16d0_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/makermatic.h"

extern unsigned char target_020ca010[];   /* probably the menu music player */
void ResetMenuSoundState(void *player, int frames);
void ShowControlWithParams(SceneFade *fade, int mode, int frames, int a, int b);
void ActivateButtonAndPlaySound(MakerMatic *scene, MakerMaticSprite *button, int a, int b, int c);

/* Press handler of the import button: fades out into the shop
 * (MAKERMATIC_CB_OPEN_SHOP) and fades the music. */
void PressMakerSlotImport(MakerMatic *scene, MakerMaticSprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, 16, 1, 1);
    MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_SHOP);
    ResetMenuSoundState(target_020ca010, MAKERMATIC_MUSIC_FADE_FRAMES);
}
