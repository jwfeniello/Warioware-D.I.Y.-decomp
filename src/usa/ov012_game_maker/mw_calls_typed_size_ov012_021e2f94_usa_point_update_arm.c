/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndLengthPreviewPass ov012_021e2f94_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c
#define StartMotionDelay target_0200f274
/* NAMES END */
typedef unsigned short u16;
typedef short s16;
#include "wwdiy/microgame_maker.h"


extern SceneCallback gMakerCallbacks[];
/* Entry 3 of gMakerCallbacks, RestartControlSpriteAnimation. */
#define MAKER_CB_RESTART_PREVIEW 3
void SetSpriteAnimationIndex(void *, s16);
void StartMotionDelay(void *, u16);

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
