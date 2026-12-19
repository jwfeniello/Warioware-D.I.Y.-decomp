/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateWonOutro ov024_021ecd7c_usa_flowtables
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetOrbulonBoosterAnimations target_021ef7e8
#define GetOrbulonRocketAnimation target_021ef6ec
#define LinearInterpolate target_0200c4b8
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg2 target_021ef2e0
#define ScrollOrbulonSky target_021ef5f8
#define SetOrbulonBoosterY target_021ef77c
#define SetOrbulonMainBg1 target_021ef100
#define InterpolateQuadratic target_0200c4e8
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int SetSpriteAnimationIfChanged();
int SetOrbulonSubBg1();
int SetOrbulonMainBg2();
int SetOrbulonSubBg2();
int ScrollOrbulonSky();
int SetOrbulonBoosterY();
int SetOrbulonBoosterAnimations();
void SetOrbulonMainBg1();
short GetOrbulonRocketAnimation();
int LinearInterpolate();
int InterpolateQuadratic();

/* The other columns of gOrbulonSmokeSinks: the original has the
 * address of each one, which the build links as symbols of their
 * own. */
#define stepMainBg1 target_021ef95c
#define stepMainBg2 target_021ef960
#define stepSubBg1 target_021ef964
#define stepSubBg2 target_021ef968
extern int stepMainBg1[][5], stepMainBg2[][5], stepSubBg1[][5], stepSubBg2[][5];

/* Every frame after a won game: the rocket squashes (tick 9) and rises
 * (16) while two small rockets come up beside it on both screens, ignite
 * and (from 46) fly off at the top; the sky scrolls by. */
void OrbulonStage_UpdateWonOutro(OrbulonStage *stage, int time) {
    int ticks;
    int i;

    ticks = STAGE_TICKS(time);
    if (ticks >= 16) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                         ORBULON_POSE_RISES));
    } else if (ticks >= 9) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                         ORBULON_POSE_SQUASHED));
    }
    if (ticks <= 15) {
        stage->boosterY = LinearInterpolate(ticks, 0, 15, ORBULON_PIXELS(640), ORBULON_PIXELS(416));
    } else if (ticks <= 45) {
        SetOrbulonBoosterAnimations(stage, ORBULON_MAIN_BOOSTER_IGNITES, ORBULON_BOOSTER_FLIES);
    } else {
        stage->boosterY =
            InterpolateQuadratic(ticks, 45, 105, ORBULON_PIXELS(416), ORBULON_PIXELS(-128));
        SetOrbulonBoosterAnimations(stage, ORBULON_BOOSTER_FLIES, ORBULON_BOOSTER_FLIES);
    }
    SetOrbulonBoosterY(stage, stage->boosterY >> 12);
    stage->skyScroll =
        LinearInterpolate(ticks, 1, 105, stage->skyScrollFrom, stage->skyScrollTo);
    for (i = 0; i < ORBULON_SINK_STEPS; i++) {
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
