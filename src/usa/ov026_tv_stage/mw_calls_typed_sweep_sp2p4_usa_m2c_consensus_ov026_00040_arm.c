/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideTvMessageOut ov026_021ec780_usa_m2c_consensus_sweep_sp2p4_byte
#define _s32_div_f target_020b3f68
#define MoveDisplayObjectTo target_0200f084
#define gPlayTempo target_020c0b70
/* NAMES END */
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
