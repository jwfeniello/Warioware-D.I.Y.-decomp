typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern u8 gMakerWorkGame[];
extern u8 gSaveManagerHigh[];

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
    SetMotionReverse(&scene->importAnimationWidgets[IMPORT_ANIMATION_OK], active);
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
