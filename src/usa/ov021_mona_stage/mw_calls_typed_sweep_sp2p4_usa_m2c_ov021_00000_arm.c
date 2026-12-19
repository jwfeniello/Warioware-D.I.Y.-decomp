/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnSpeedUp ov021_021eaa20_usa_m2c_sweep_sp2p4_byte
#define MonaStage_OnBoss ov021_021eaac8_usa_m2c_sweep_sp2p4_byte
#define MonaStage_SlideBannerIn ov021_021ecd9c_usa_m2c_sweep_sp2p4_natural
#define PlaySoundIfEnabled target_02005b84
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObject target_0200ef44
#define MoveDisplayObjectTo target_0200f084
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

void PlaySoundIfEnabled();
void SetSpriteAnimationIndex();
void SetControlVisibility();
void PlaceDisplayObject();
void MoveDisplayObjectTo();
void target_021ecd9c(); /* MonaStage_SlideBannerIn below */
int _s32_div_f();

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
