/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMakerImportAnimationsButton ov012_021e94fc_usa_lines
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define CountArtBlocks target_02031200
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

void SetAnimationActive(void *control, s32 active);
void SetEntryAnimation(void *control, s32 animation, s32 frame);
extern u8 gMakerWorkGame[];
extern u8 gSaveManagerHigh[];
extern s32 gMakerObject;
s32 CountArtBlocks(void *game, s32 object, s32 animation);
s32 GetFreeObjectTileCount(void *game);

/* Updates the animation chooser's OK button: animated only while some
 * animation is marked "Gimme", greyed out when the marked animations do
 * not fit in the free capacity of the game being edited. */
void UpdateMakerImportAnimationsButton(MicrogameMaker *scene) {
    s32 active;
    s32 points;
    s32 animation;
    s32 cost;
    s32 i;

    points = GetFreeObjectTileCount(gMakerWorkGame);
    cost = 0;
    i = 0;
    do {
        if (scene->importAnimations[i] != 0) {
            cost += CountArtBlocks(*(void **)(gSaveManagerHigh + MAKER_GAME_OFFSET), gMakerObject, i);
        }
        i += 1;
    } while (i < MAKER_ANIMATIONS);
    if (cost > 0) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK], active);
    if (cost == 0) {
        return;
    }
    if (points >= cost) {
        animation = 0;
    } else {
        animation = MAKER_BUTTON_VIEW;
    }
    SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK], 0, animation);
}
