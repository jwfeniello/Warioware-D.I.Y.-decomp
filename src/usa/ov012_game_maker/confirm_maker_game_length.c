typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern SceneCallback gMakerCallbacks[];

/* The length picker's OK button (lengthWidgets[LENGTH_BUTTON_OK]): the
 * info tab's length item shows the length chosen, the cancel button's
 * animation stops, and the scene's control closes with input locked;
 * MAKER_CB_STORE_LENGTH then writes the length into the game. */
void ConfirmMakerGameLength(MicrogameMaker *scene, MakerWidget *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    SetEntryAnimation(&scene->infoWidgets[INFO_LENGTH], 0, scene->lengthChoice);
    SetMotionReverse(&scene->lengthWidgets[LENGTH_BUTTON_CANCEL], 0);
    MAKER_BASE_WIDGET_FLAGS(scene) &= ~MAKER_ACTIVE;
    scene->base.control.flags |= MAKER_LOCKED;
    StartMotionDelay(&scene->base.control, MAKER_ANIMATION_CLOSE);
    {
        SceneCallback done = gMakerCallbacks[MAKER_CB_STORE_LENGTH];
        done.adjust -= SCENE_CALLBACK_ADJUST;
        scene->base.control.done = done;
    }
}
