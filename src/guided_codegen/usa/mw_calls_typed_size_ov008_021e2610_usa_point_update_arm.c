/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveGameLengthDemoRunner ov008_021e2610_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "wwdiy/makermatic.h"

void SetSpriteAnimationIndex(void *image, short animation);
void MoveWidgetToAbsolutePositionAlt(void *control, short x, int y, unsigned short frames, unsigned char mode);
void RestartControlAnimation(void *control, unsigned short frames);

#define RUNNER_ANIM_MOVE 0x7B
#define RUNNER_END_X 0xC8
#define RUNNER_Y 0x68
#define RUNNER_MOVE_FRAMES 0x3C

/* The length demonstration's third step (MAKERMATIC_CB_LENGTH_DEMO_MOVE):
 * the runner shows animation 123 and moves to (200, 104) in 60 frames;
 * then MAKERMATIC_CB_LENGTH_DEMO_END. */
void MoveGameLengthDemoRunner(MakerMatic *scene) {
    SetSpriteAnimationIndex(scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER].image, RUNNER_ANIM_MOVE);
    MoveWidgetToAbsolutePositionAlt(&scene->lengthSprites[MAKERMATIC_LENGTH_RUNNER], RUNNER_END_X, RUNNER_Y,
                                    RUNNER_MOVE_FRAMES, 1);
    RestartControlAnimation(&scene->lengthList, RUNNER_MOVE_FRAMES);
    MAKERMATIC_SET_CALLBACK(scene->lengthList.done, MAKERMATIC_CB_LENGTH_DEMO_END);
}
