/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_OnLevelUp ov023_021eb904_usa_ShuffleStageSequence
#define NextMicrogameRandomValue target_01ff8024
#define gRandom target_01ffe200
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundIfEnabled target_02005b84
#define gPlayTempo target_020c0b70
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

extern "C" {
unsigned NextMicrogameRandomValue(void *);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short),
    PlaySoundIfEnabled(void *, int);
}

// The level is done: prepares the visit to the mask boutique
// (AshleyStage_UpdateLevelUp). Draws how many masks Ashley will try on (one
// time in ten 1, four times 3, twice 5, three times 10) and deals them from
// the shuffled 17. The first is never one that frightens Red; half of the
// time the last one is. Her own face under the last mask may also have
// another look (lastFace).
extern "C" void AshleyStage_OnLevelUp(AshleyStage *stage) {
  int deck[ASHLEY_MASKS];
  stage->levelUpPhase = ASHLEY_LEVEL_UP_NAME;
  stage->maskTimer = 0;
  stage->masksShown = 0;
  stage->lastFace = 0;
  if (NextMicrogameRandomValue(&gRandom) % 5 == 0)
    stage->lastFace = 1;
  unsigned roll = NextMicrogameRandomValue(&gRandom) % 10;
  if (roll == 0)
    stage->maskCount = 1;
  else if (roll <= 4)
    stage->maskCount = 3;
  else if (roll <= 6)
    stage->maskCount = 5;
  else {
    stage->maskCount = ASHLEY_MASKS_WORN;
    stage->lastFace = 2;
  }
  for (int i = 0; i < ASHLEY_MASKS; i++)
    deck[i] = i;
  for (int i = ASHLEY_MASKS - 1; i > 0; i--) {
    int j = NextMicrogameRandomValue(&gRandom) % (i + 1);
    int mask = deck[i];
    deck[i] = deck[j];
    deck[j] = mask;
  }
  if (ASHLEY_MASK_IS_SCARY(deck[0]))
    for (int i = ASHLEY_MASKS - 1; i >= 0; i--) {
      int mask = deck[i];
      if (!ASHLEY_MASK_IS_SCARY(mask)) {
        deck[i] = deck[0];
        deck[0] = mask;
        break;
      }
    }
  if ((NextMicrogameRandomValue(&gRandom) & 1) && stage->maskCount > 1)
    for (int i = ASHLEY_MASKS - 1; i >= 0; i--) {
      int mask = deck[i];
      if (ASHLEY_MASK_IS_SCARY(mask)) {
        deck[i] = deck[stage->maskCount - 1];
        deck[stage->maskCount - 1] = mask;
        break;
      }
    }
  for (int i = 0; i < stage->maskCount; i++)
    stage->masks[i] = deck[i];
  SPRITE_SPEED(&stage->red) = STAGE_TEMPO_SPEED(gPlayTempo);
  SetControlVisibility(&stage->red, 1);
  stage->red.x = ASHLEY_RED_X;
  stage->red.y = ASHLEY_RED_Y;
  SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_GREY);
  SetSpriteAnimationIndex(stage->name.image, ASHLEY_MAIN_NONE);
  stage->name.x = 48;
  stage->name.y = 24;
  SetControlVisibility(&stage->name, 0);
  PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_LEVEL_UP);
}
