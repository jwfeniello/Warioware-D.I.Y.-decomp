/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateRoundStart ov024_021ec170_usa_flowtables
#define GetOrbulonRocketAnimation target_021ef6ec_a3
#define SetSpriteAnimationIfChanged target_0200aa6c_a3
#define ScrollOrbulonSky target_021ef5f8
#define LinearInterpolate target_0200c4b8
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg2 target_021ef2e0
#define OrbulonStage_UpdateRoundStart_data_021efb14 target_021efb14
#define OrbulonStage_UpdateRoundStart_data_021efb18 target_021efb18
#define OrbulonStage_UpdateRoundStart_data_021efb1c target_021efb1c
#define OrbulonStage_UpdateRoundStart_data_021efb20 target_021efb20
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

short GetOrbulonRocketAnimation(int stage, int lives, int pose);
int LinearInterpolate(int, int, int, int, int);
/* The third argument is left over in the original's register. */
void SetSpriteAnimationIfChanged(void *image, int animation, int);
void SetOrbulonMainBg1(OrbulonStage *, int);
void SetOrbulonSubBg1(OrbulonStage *, int);
void SetOrbulonMainBg2(OrbulonStage *, int);
void SetOrbulonSubBg2(OrbulonStage *, int);
void ScrollOrbulonSky(OrbulonStage *, int);

/* The other columns of gOrbulonRoundScenery: the original has the
 * address of each one, which the build links as symbols of their
 * own. */
#define stepMainBg1 OrbulonStage_UpdateRoundStart_data_021efb14
#define stepMainBg2 OrbulonStage_UpdateRoundStart_data_021efb18
#define stepSubBg1 OrbulonStage_UpdateRoundStart_data_021efb1c
#define stepSubBg2 OrbulonStage_UpdateRoundStart_data_021efb20
extern int stepMainBg1[][5], stepMainBg2[][5], stepSubBg1[][5], stepSubBg2[][5];

/* Every frame of a round's start: the sky scrolls by for 60 ticks, the
 * rocket crouches (tick 61) and takes off (91) into the speed lines. */
void OrbulonStage_UpdateRoundStart(OrbulonStage *stage, int time) {
    int to;
    int ticks;
    int picture;
    int i;

    ticks = STAGE_TICKS(time);
    if (ticks < 61) {
        to = stage->skyScrollTo;
        stage->skyScroll = LinearInterpolate(ticks, 0, 60, stage->skyScrollFrom, to);
    }
    if (ticks >= 91) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              (int)GetOrbulonRocketAnimation((int)stage, stage->play.lives,
                                                              ORBULON_POSE_RISES),
                              (int)stage + 0x3280);
    } else if (ticks >= 61) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              (int)GetOrbulonRocketAnimation((int)stage, stage->play.lives,
                                                              ORBULON_POSE_CROUCHES),
                              (int)stage + 0x3280);
    }
    for (i = 0; i < ORBULON_ROUND_STEPS; i++) {
        if (ticks <= gOrbulonRoundScenery[i].end) {
            SetOrbulonMainBg1(stage, stepMainBg1[i][0]);
            picture = stepMainBg2[i][0];
            SetOrbulonMainBg2(stage, picture);
            SetOrbulonSubBg1(stage, stepSubBg1[i][0]);
            SetOrbulonSubBg2(stage, stepSubBg2[i][0]);
            if (picture != ORBULON_MAIN_SKY) {
                ScrollOrbulonSky(stage, 0);
                return;
            }
            ScrollOrbulonSky(stage, 1);
            return;
        }
    }
}
