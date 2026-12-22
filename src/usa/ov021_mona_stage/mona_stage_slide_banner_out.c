#include "wwdiy/mona_stage.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

void MoveDisplayObjectTo(StageSprite *, short, int, unsigned short, u8);

/* Slides the banner out to the left, in 24 ticks at the current tempo. */
void MonaStage_SlideBannerOut(MonaStage *stage) {
    MoveDisplayObjectTo(&stage->banner, -128, 90, (unsigned short)_s32_div_f(24 * PLAY_TEMPO_BASE, gPlayTempo), MOTION_CURVE_EASE_OUT);
    stage->bannerLeaving = 1;
}
