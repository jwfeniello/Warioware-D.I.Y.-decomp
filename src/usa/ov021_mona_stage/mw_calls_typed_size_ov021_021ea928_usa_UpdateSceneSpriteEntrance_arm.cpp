/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateWonLifeOutro ov021_021ea928_usa_UpdateSceneSpriteEntrance
#define NNS_G2dGetAnimCtrlCurrentFrame target_02088938
#define SetSpriteAnimationIndex target_0200aa2c
#define MonaStage_SlideBannerOut target_021ece3c
#define gPlayMaxLives target_021a2c44
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
void SetSpriteAnimationIndex(SpriteImage *, int);
int NNS_G2dGetAnimCtrlCurrentFrame(u8 *);
void MonaStage_SlideBannerOut(MonaStage *);
}

/* Hook updateWonLifeOutro: the same as updateWonOutro, and when the torch
 * of the life won back has caught fire, every torch starts its plain
 * animation, so that they burn in step. The "1-UP!" banner leaves by tick
 * 105. */
extern "C" void MonaStage_UpdateWonLifeOutro(MonaStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  ((MicrogamePlayScene *)stage)->updateWonOutro(time);
  /* NNS_G2dGetAnimCtrlCurrentFrame: probably the number of the cell animation's
   * current frame; 6 is the last one of MONA_SEQUENCE_TORCH_LIT. */
  if (NNS_G2dGetAnimCtrlCurrentFrame(MONA_TORCH(stage)[stage->play.lives].image.animation) == 6 &&
      stage->torches[stage->play.lives].image.sequence == MONA_SEQUENCE_TORCH_LIT) {
    for (int i = 0; i < gPlayMaxLives; ++i) {
      StageSprite *torch = &stage->torches[i];
      SetSpriteAnimationIndex(&torch->image, MONA_SEQUENCE_TORCH);
      STAGE_SPRITE_SPEED(torch) = PLAY_TICKS_PER_FRAME(gPlayTempo);
    }
  }
  if (!stage->bannerLeaving && tick >= 105 - STAGE_FRAMES(24))
    MonaStage_SlideBannerOut(stage);
}
