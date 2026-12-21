#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
int GetOrbulonRocketAnimation(OrbulonStage *, int lives, int pose);
void SetControlVisibility(void *, int), SetOrbulonLoosePartY(OrbulonStage *, int),
    SetSpriteAnimationIfChanged(void *, int), SetOrbulonMainBg1(OrbulonStage *, int),
    SetOrbulonMainBg2(OrbulonStage *, int), SetOrbulonSubBg1(OrbulonStage *, int),
    SetOrbulonSubBg2(OrbulonStage *, int),
    ScrollOrbulonSky(OrbulonStage *, int);
int InterpolateQuadratic(int, int, int, int, int),
    InterpolateQuadraticOut(int, int, int, int, int),
    LinearInterpolate(int, int, int, int, int);
}
// The other columns of gOrbulonWonLifeScenery: the original has the address
// of each one, which the build links as symbols of their own.
#define stepMainBg1 OrbulonStage_UpdateWonLifeOutro_data_021efc2c
#define stepMainBg2 OrbulonStage_UpdateWonLifeOutro_data_021efc30
#define stepSubBg1 OrbulonStage_UpdateWonLifeOutro_data_021efc34
#define stepSubBg2 OrbulonStage_UpdateWonLifeOutro_data_021efc38
extern "C" int stepMainBg1[][5], stepMainBg2[][5], stepSubBg1[][5], stepSubBg2[][5];

// Every frame while a life comes back: a new stage, its flame below it,
// flies up through both screens (ticks 16-40) and docks with a flash; from
// 41 on the rocket is one stage longer. "1-Up" flies in from the right and
// leaves at the left; the sky scrolls by.
extern "C" void OrbulonStage_UpdateWonLifeOutro(OrbulonStage *stage, int time) {
  int position;
  int ticks;

  int k;
  int j;

  ticks = STAGE_TICKS(time);
  if (ticks > 65) {
    SetControlVisibility(&stage->burst, 0);
  } else if (ticks > 40) {
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                     ORBULON_POSE_GAINS_STAGE));
    SetSpriteAnimationIfChanged(stage->burst.image, ORBULON_SUB_BURST);
    SetControlVisibility(&stage->burst, 1);
  }
  if ((ticks >= 16) && (ticks <= 40)) {
    k = 0;
    do {
      SetControlVisibility(&stage->loosePart[k], 1);
      k += 1;
    } while (k < 2);
    position = InterpolateQuadratic(ticks, 16, 40, ORBULON_PIXELS(456), ORBULON_PIXELS(122));
    stage->loosePartY = position;
    SetOrbulonLoosePartY(stage, (stage->loosePartY >> 12));
  } else {
    j = 0;
    do {
      SetControlVisibility(&stage->loosePart[j], 0);
      j += 1;
    } while (j < 2);
  }
  {
    short y = (short)((stage->loosePartY >> 12) - 74);
    stage->flames[0].x = 128;
    stage->flames[0].y = y;
  }
  if (ticks > 65) {
    SetControlVisibility(&stage->flames[0], 0);
  } else if (ticks > 40) {
    SetSpriteAnimationIfChanged(stage->flames[0].image, ORBULON_FLAME);
  }
  if (ticks >= 99) {
    stage->caption.x = (short)InterpolateQuadratic(ticks, 99, 105, 128, -128);
  } else if ((ticks < 9) && (ticks >= 1)) {
    stage->caption.x = InterpolateQuadraticOut(ticks, 1, 8, 384, 128);
    SetControlVisibility(&stage->caption, 1);
  }
  stage->skyScroll = LinearInterpolate(ticks, 0, 240, stage->skyScrollFrom, stage->skyScrollTo);
  for (int i = 0; i < ORBULON_WON_LIFE_STEPS; ++i) {
    if (ticks <= gOrbulonWonLifeScenery[i].end) {
      SetOrbulonMainBg1(stage, stepMainBg1[i][0]);
      SetOrbulonMainBg2(stage, stepMainBg2[i][0]);
      SetOrbulonSubBg1(stage, stepSubBg1[i][0]);
      SetOrbulonSubBg2(stage, stepSubBg2[i][0]);
      ScrollOrbulonSky(stage, 1);
      return;
    }
  }
}
