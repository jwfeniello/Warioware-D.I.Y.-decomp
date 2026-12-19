/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideTvMessageIn ov026_021ec6f0_usa_parameter_types
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void PlaceDisplayObject();
extern void MoveDisplayObjectTo();

/* Slides a message ("SPEED UP", "BOSS STAGE", "1UP" or "GAME OVER",
 * gTvMessage*[style]) in from the right to the middle of the bottom screen,
 * in 24 ticks, slowing down. */
void SlideTvMessageIn(TvStage *stage, short animation)
{
    int frames;

    SetSpriteAnimationIndex(stage->message.image, (short)animation);
    PlaceDisplayObject(&stage->message, TV_MESSAGE_RIGHT, TV_MESSAGE_Y);
    SetControlVisibility(&stage->message, 1);
    frames = TV_MESSAGE_SLIDE_FRAMES(gPlayTempo);
    MoveDisplayObjectTo(&stage->message, TV_MESSAGE_CENTER, TV_MESSAGE_Y,
                                    (unsigned short)frames, MOTION_CURVE_EASE_OUT);
    stage->messageState = TV_MESSAGE_SHOWN;
}
