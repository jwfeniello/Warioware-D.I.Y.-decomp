/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasObjectAnimationPlayedOnce main_02033198_usa_ast
#define GetObjectArtRate target_020310a4
#define GetObjectArtFrameCount target_02031458
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;

/* The art's rate (SavedArt.rate) and frame count. */
extern s32 GetObjectArtRate(u8 *game, s32 object, s32 art);
extern s32 GetObjectArtFrameCount(u8 *game, s32 object, s32 art);
/* data_020b7d60 (proposed gDisplayFrameTimes): time per frame by rate. */
extern u32 target_020b7d60[];

/* The time a one-frame art counts as played: 60 ticks. */
#define SINGLE_FRAME_TIME 0x3c000

/* Returns 1 once the sprite's animation has played through: for one frame
 * after SINGLE_FRAME_TIME, else after frame count * time per frame (by the
 * sprite's rate, or the art's own when it is -1). 0 without a game. */
s32 HasObjectAnimationPlayedOnce(DisplaySprite *sprite)
{
  u8 *game;
  s32 frames;
  s32 artRate;
  u32 rate;
  u32 frameTime;
  game = sprite->game;
  if (game == 0)
  {
    return 0;
  }
  frames = GetObjectArtFrameCount(game, sprite->object, sprite->art);
  artRate = GetObjectArtRate(sprite->game, sprite->object, sprite->art);
  rate = sprite->rate;
  frameTime = target_020b7d60[(rate == (u32) ANIMATION_RATE_DEFAULT) ? artRate : rate];
  if (((u32) frames) == ((u32) 1))
  {
    return sprite->elapsed >= SINGLE_FRAME_TIME;
  }
  return sprite->elapsed >= ((s32) (frameTime * frames));
}
