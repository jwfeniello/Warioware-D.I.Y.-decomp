/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_UpdateSpeedUp ov024_021ed560_usa_compiler_levels
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define GetOrbulonRocketAnimation target_021ef6ec
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg2 target_021ef2e0
#define ScrollOrbulonSky target_021ef5f8
#define SetOrbulonMainBg1 target_021ef100
#define LinearInterpolate target_0200c4b8
#define InterpolateQuadratic target_0200c4e8
#define InterpolateQuadraticOut target_0200c558
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int SetSpriteAnimationIndex();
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

/* The other columns of gOrbulonSmokeSinks: the original has the
 * address of each one, which the build links as symbols of their
 * own. */
#define stepMainBg2 target_021ef960
#define stepSubBg2 target_021ef968
extern int stepMainBg2[][5], stepSubBg2[][5];
/* Read through the byte offset of the step, as the original does. */
#define STEP_VALUE(column) (*(int *)((unsigned char *)(column) + row))

/* Every frame of the speed-up screen: the rocket stretches (tick 26) and
 * rises (31), long flames shoot from it across both screens, "SpeedUp"
 * flies in from the right, stays and leaves at the left, and the sky
 * scrolls by. */
void OrbulonStage_UpdateSpeedUp(OrbulonStage *stage, int time) {
    int ticks;
    int row;
    int i;
    int hidden;
    int shown;

    ticks = STAGE_TICKS(time);
    if (ticks > 225) {
        hidden = 0;
        do {
            SetControlVisibility(&stage->flames[hidden], 0);
            hidden += 1;
        } while (hidden < 2);
    } else if (ticks > 220) {
        SetSpriteAnimationIndex(stage->flames[0].image, ORBULON_FLAME);
        SetSpriteAnimationIndex(stage->flames[1].image, ORBULON_FLAME);
        stage->flames[0].x = 128;
        stage->flames[0].y = 50;
        stage->flames[1].x = 128;
        stage->flames[1].y = 50 + ORBULON_SCREEN_STEP;
    } else if (ticks > 35) {
        SetSpriteAnimationIndex(stage->flames[0].image, ORBULON_FLAME_LONG);
        SetSpriteAnimationIndex(stage->flames[1].image, ORBULON_FLAME_LONG);
        stage->flames[0].x = 128;
        stage->flames[0].y = 40;
        stage->flames[1].x = 128;
        stage->flames[1].y = 40 + ORBULON_SCREEN_STEP;
    } else if (ticks > 30) {
        shown = 0;
        do {
            SetControlVisibility(&stage->flames[shown], 1);
            shown += 1;
        } while (shown < 2);
    }
    if (ticks >= 226) {
        stage->caption.x = (short)InterpolateQuadratic(ticks, 226, 240, 128, -128);
    } else if ((ticks < 39) && (ticks >= 31)) {
        stage->caption.x = (short)InterpolateQuadraticOut(ticks, 31, 38, 384, 128);
        SetControlVisibility(&stage->caption, 1);
    }
    if (ticks >= 226) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                         ORBULON_POSE_STANDS));
    } else if (ticks >= 31) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                         ORBULON_POSE_RISES));
    } else if (ticks >= 26) {
        SetSpriteAnimationIfChanged(stage->rocket.image,
                              GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                         ORBULON_POSE_STRETCHES));
    }
    stage->skyScroll = LinearInterpolate(ticks, 0, PLAY_SPEED_UP_TICKS, stage->skyScrollFrom,
                                         stage->skyScrollTo);
    for (i = 0; i < ORBULON_SINK_STEPS; i++) {
        row = i * sizeof(OrbulonStep);
        if (ticks <= STEP_VALUE(gOrbulonSmokeSinks)) {
            SetOrbulonMainBg1(stage, ORBULON_NO_PICTURE);
            SetOrbulonMainBg2(stage, STEP_VALUE(stepMainBg2));
            SetOrbulonSubBg1(stage, ORBULON_NO_PICTURE);
            SetOrbulonSubBg2(stage, STEP_VALUE(stepSubBg2));
            ScrollOrbulonSky(stage, 1);
            return;
        }
    }
}
