#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int SetSpriteAnimationIfChanged();
int SetControlVisibility();
int SetOrbulonSubBg1();
int SetOrbulonMainBg2();
int SetOrbulonSubBg2();
int ScrollOrbulonSky();
void SetOrbulonMainBg1();
short GetOrbulonRocketAnimation();
int LinearInterpolate();
int InterpolateQuadratic();
int InterpolateQuadraticOut();

/* The other columns of gOrbulonBossScenery: the original has the
 * address of each one, which the build links as symbols of their
 * own. */
#define stepMainBg1 OrbulonStage_UpdateBoss_data_021f0208
#define stepMainBg2 OrbulonStage_UpdateBoss_data_021f020c
#define stepSubBg1 OrbulonStage_UpdateBoss_data_021f0210
#define stepSubBg2 OrbulonStage_UpdateBoss_data_021f0214
extern int stepMainBg1[][5], stepMainBg2[][5], stepSubBg1[][5], stepSubBg2[][5];

/* Every frame of the boss screen: "BossStage" flies in from the right,
 * stays and leaves at the left; the smoke is orange, the sky scrolls by. */
void OrbulonStage_UpdateBoss(OrbulonStage *stage, int time) {
    int ticks;
    int i;

    ticks = STAGE_TICKS(time);
    if (ticks >= 234) {
        stage->caption.x = (short)InterpolateQuadratic(ticks, 234, 240, 128, -128);
    } else if ((ticks < 39) && (ticks >= 31)) {
        stage->caption.x = (short)InterpolateQuadraticOut(ticks, 31, 38, 384, 128);
        SetControlVisibility(&stage->caption, 1);
    }
    if (ticks >= 226) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                         ORBULON_POSE_STANDS));
    }
    stage->skyScroll = LinearInterpolate(ticks, 0, PLAY_BOSS_TICKS, stage->skyScrollFrom,
                                         stage->skyScrollTo);
    for (i = 0; i < ORBULON_BOSS_STEPS; i++) {
        if (ticks <= gOrbulonBossScenery[i].end) {
            SetOrbulonMainBg1(stage, stepMainBg1[i][0]);
            SetOrbulonMainBg2(stage, stepMainBg2[i][0]);
            SetOrbulonSubBg1(stage, stepSubBg1[i][0]);
            SetOrbulonSubBg2(stage, stepSubBg2[i][0]);
            ScrollOrbulonSky(stage, 1);
            return;
        }
    }
}
