typedef unsigned short u16;
typedef short s16;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_graphics.h"


extern SceneCallback gMakerCallbacks[];
/* Entry 3 of gMakerCallbacks, RestartControlSpriteAnimation. */
#define MAKER_CB_RESTART_PREVIEW 3

#define PREVIEW_SPRITE_END 0xC8

/* Shows the end sprite on both length previews and runs the length
 * picker's animation for 15 frames, with callback 3 at its end. */
void EndLengthPreviewPass(MicrogameMaker *scene) {
    SetSpriteAnimationIndex(scene->shortPreview[0].image, PREVIEW_SPRITE_END);
    SetSpriteAnimationIndex(scene->longPreview[0].image, PREVIEW_SPRITE_END);
    StartMotionDelay(&scene->lengthPicker, 0xFU);
    {
        SceneCallback step = gMakerCallbacks[MAKER_CB_RESTART_PREVIEW];
        step.adjust -= SCENE_CALLBACK_ADJUST;
        scene->lengthPicker.done = step;
    }
}
