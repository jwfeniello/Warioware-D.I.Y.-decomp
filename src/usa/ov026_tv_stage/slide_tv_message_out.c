#include "wwdiy/tv_stage.h"

int _s32_div_f(int, int);
void MoveDisplayObjectTo(StageSprite *, short x, int y, unsigned short frames,
                                     unsigned char curve);

/* Slides the message out to the left, in 24 ticks, slowing down. */
void SlideTvMessageOut(TvStage *stage) {
    MoveDisplayObjectTo(&stage->message, TV_MESSAGE_LEFT, TV_MESSAGE_Y,
                                    (unsigned short)_s32_div_f(0xB40, gPlayTempo), MOTION_CURVE_EASE_OUT);
    stage->messageState = TV_MESSAGE_GONE;
}
