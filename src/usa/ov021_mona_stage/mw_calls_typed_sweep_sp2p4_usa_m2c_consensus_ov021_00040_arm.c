/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_SlideBannerOut ov021_021ece3c_usa_m2c_consensus_sweep_sp2p4_byte
#define _s32_div_f target_020b3f68
#define MoveDisplayObjectTo target_0200f084
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

int _s32_div_f(int, int);
void MoveDisplayObjectTo(StageSprite *, short, int, unsigned short, u8);

/* Slides the banner out to the left, in 24 ticks at the current tempo. */
void MonaStage_SlideBannerOut(MonaStage *stage) {
    MoveDisplayObjectTo(&stage->banner, -128, 90, (unsigned short)_s32_div_f(24 * PLAY_TEMPO_BASE, gPlayTempo), MOTION_CURVE_EASE_OUT);
    stage->bannerLeaving = 1;
}
