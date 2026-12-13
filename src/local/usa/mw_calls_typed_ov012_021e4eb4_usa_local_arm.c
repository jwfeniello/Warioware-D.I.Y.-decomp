/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleMakerImportAnimation ov012_021e4eb4_usa_local
#define PlaySoundEffect target_02005ba4
#define SetAnimationActive target_0200ee2c
#define LayoutMakerAnimationPreviews target_021e896c
#define UpdateMakerImportAnimationsButton target_021e94fc
#define DrawMakerImportAnimationRow target_021e95a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern s32 gMakerObject;
void PlaySoundEffect(void *sound, s32 effect);
void SetAnimationActive(void *control, s32 active);
void LayoutMakerAnimationPreviews(MicrogameMaker *scene, s32 object, s32 onlyMarked);
void UpdateMakerImportAnimationsButton(MicrogameMaker *scene);
void DrawMakerImportAnimationRow(MicrogameMaker *scene, s32 animation);

/* Press handler of the animation chooser's toggles (id = the animation):
 * switches the animation between "Gimme" (imported) and "Nah" with their
 * sounds, redraws its row, the OK button and the previews of the marked
 * animations, and restarts the cost animation. */
void ToggleMakerImportAnimation(MicrogameMaker *scene, MakerWidget *toggle) {
    s32 sound;
    u32 gimme;
    u8 animation;

    animation = toggle->id;
    if (scene->importAnimations[animation] == 0) {
        gimme = 1;
    } else {
        gimme = 0;
    }
    if (gimme != 0) {
        sound = MAKER_SOUND_GIMME;
    } else {
        sound = MAKER_SOUND_NAH;
    }
    PlaySoundEffect(scene->sound, sound);
    scene->importAnimations[toggle->id] = gimme;
    DrawMakerImportAnimationRow(scene, animation);
    UpdateMakerImportAnimationsButton(scene);
    LayoutMakerAnimationPreviews(scene, gMakerObject, 1);
    SetAnimationActive(&scene->costList, 0);
}
