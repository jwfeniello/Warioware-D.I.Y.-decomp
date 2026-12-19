/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateLostOutro ov024_021ecf38_usa_AdvanceSceneSelectionEntrance
#define SetSpriteAnimationIfChanged target_0200aa6c
#define GetOrbulonRocketAnimation target_021ef6ec
#define SetControlVisibility target_0200ea20
#define SetOrbulonLoosePartY target_021ef748
#define PlaySoundEffect target_02005ba4
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonSubBg2 target_021ef2e0
#define ScrollOrbulonSky target_021ef5f8
#define CubicInterpolate target_0200c51c
#define InterpolateQuadraticOut target_0200c558
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
int GetOrbulonRocketAnimation(OrbulonStage *, int lives, int pose);
void SetControlVisibility(void *, int), SetOrbulonLoosePartY(OrbulonStage *, int),
    SetSpriteAnimationIfChanged(void *, int), PlaySoundEffect(void *, int),
    SetOrbulonMainBg1(OrbulonStage *, int), SetOrbulonMainBg2(OrbulonStage *, int),
    SetOrbulonSubBg1(OrbulonStage *, int),
    SetOrbulonSubBg2(OrbulonStage *, int),
    ScrollOrbulonSky(OrbulonStage *, int);
int CubicInterpolate(int, int, int, int, int), InterpolateQuadraticOut(int, int, int, int, int);
}
// The other columns of gOrbulonSmokeSinks: the original has the address of
// each one, which the build links as symbols of their own.
#define stepMainBg1 target_021ef95c
#define stepMainBg2 target_021ef960
#define stepSubBg1 target_021ef964
#define stepSubBg2 target_021ef968
extern "C" int stepMainBg1[][5], stepMainBg2[][5], stepSubBg1[][5], stepSubBg2[][5];

// Every frame after a lost game: the rocket squashes, its lowest stage
// comes off in a puff of smoke (tick 21) and falls out of the picture (from
// 36, with a sound), and Orbulon cries (from 46). With no life left there
// is no stage to fall. `lives` already counts without the lost one.
extern "C" void OrbulonStage_UpdateLostOutro(OrbulonStage *stage, int time) {
  int position;
  int ticks;

  int k;
  int j;

  ticks = STAGE_TICKS(time);
  if (ticks >= 46) {
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives + 1,
                                                     ORBULON_POSE_CRIES));
  } else if (ticks >= 21) {
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives + 1,
                                                     ORBULON_POSE_LOSES_STAGE));
  } else if (ticks >= 16) {
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives + 1,
                                                     ORBULON_POSE_SQUASHED));
  }
  if (stage->play.lives != 0) {
    if (ticks >= 36) {
      k = 0;
      do {
        SetControlVisibility(&stage->loosePart[k], 1);
        k += 1;
      } while (k < 2);
      position = CubicInterpolate(ticks, 36, 60, ORBULON_PIXELS(114), ORBULON_PIXELS(480));
      stage->loosePartY = position;
      SetOrbulonLoosePartY(stage, (stage->loosePartY >> 12));
      if (stage->fallSoundPlayed == 0) {
        PlaySoundEffect(stage->sound, ORBULON_SOUND_STAGE_FALLS);
        stage->fallSoundPlayed = 1U;
      }
    } else if (ticks >= 21) {
      j = 0;
      do {
        SetControlVisibility(&stage->loosePart[j], 1);
        j += 1;
      } while (j < 2);
    }
  }
  if (ticks >= 21) {
    SetSpriteAnimationIfChanged(stage->smokePuff.image, ORBULON_SUB_SMOKE_PUFF);
    SetControlVisibility(&stage->smokePuff, 1);
  }
  if (ticks <= 40) {
    stage->skyScroll =
        InterpolateQuadraticOut(ticks, 0, 40, stage->skyScrollFrom, stage->skyScrollTo);
  }
  for (int i = 0; i < ORBULON_SINK_STEPS; ++i) {
    if (ticks <= gOrbulonSmokeSinks[i].end) {
      SetOrbulonMainBg1(stage, stepMainBg1[i][0]);
      SetOrbulonMainBg2(stage, stepMainBg2[i][0]);
      SetOrbulonSubBg1(stage, stepSubBg1[i][0]);
      SetOrbulonSubBg2(stage, stepSubBg2[i][0]);
      ScrollOrbulonSky(stage, 1);
      return;
    }
  }
}
