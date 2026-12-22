#include "wwdiy/mona_stage.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_system.h"

void SetSpriteAnimationIndex();
void SetControlVisibility();
void PlaceDisplayObject();
void MoveDisplayObjectTo();
void target_021ecd9c(); /* MonaStage_SlideBannerIn below */

/* Hook onSpeedUp: slides the "SPEED UP!" banner in. The dark end of the
 * corridor goes behind the light layer. */
void MonaStage_OnSpeedUp(MonaStage *stage) {
    gStageDisplay.main.priority[0] = 0;
    gStageDisplay.main.priority[1] = 1;
    gStageDisplay.main.priority[2] = 2;
    stage->corridorEnd.image.attributes = (unsigned short)((stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
    PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_SPEED_UP);
    target_021ecd9c(stage, MONA_SEQUENCE_SPEED_UP);
}

/* Hook onBoss: the same with "BOSS STAGE". */
void MonaStage_OnBoss(MonaStage *stage) {
    gStageDisplay.main.priority[0] = 0;
    gStageDisplay.main.priority[1] = 1;
    gStageDisplay.main.priority[2] = 2;
    stage->corridorEnd.image.attributes = (unsigned short)((stage->corridorEnd.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
    PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_BOSS);
    target_021ecd9c(stage, MONA_SEQUENCE_BOSS);
}

/* Slides a banner (enum MonaBottomSequence) in from the right to the
 * middle of the bottom screen, in 24 ticks at the current tempo. */
void MonaStage_SlideBannerIn(MonaStage *stage, int sequence) {
    SetSpriteAnimationIndex(&stage->banner.image, sequence);
    PlaceDisplayObject(&stage->banner, 384, 90);
    SetControlVisibility(&stage->banner, 1);
    MoveDisplayObjectTo(&stage->banner, 128, 90, (unsigned short)_s32_div_f(24 * PLAY_TEMPO_BASE, gPlayTempo), MOTION_CURVE_EASE_OUT);
    stage->banner.image.attributes = (unsigned short)((stage->banner.image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1));
    stage->bannerLeaving = 0;
}
