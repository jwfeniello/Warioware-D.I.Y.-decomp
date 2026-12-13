/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerSlotBack ov008_021e1040_usa_point_sound
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/makermatic.h"

extern unsigned char gSound[];   /* probably the menu music player */
void ResetMenuSoundState(void *player, int frames);
void StartDisplayFade(SceneFade *fade, int mode, int frames, int a, int b);
void ActivateButtonAndPlaySound(MakerMatic *scene, MakerMaticSprite *button, int a, int b, int c);

/* Press handler of the slot screen's back button (probably): fades out in
 * 8 frames into the category screen (MAKERMATIC_CB_BACK_TO_CATEGORIES)
 * and fades the music. */
void PressMakerSlotBack(MakerMatic *scene, MakerMaticSprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 4, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 8, 1, 1);
    MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_BACK_TO_CATEGORIES);
    ResetMenuSoundState(gSound, MAKERMATIC_MUSIC_FADE_FRAMES);
}
