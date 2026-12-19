/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnLevelUp ov024_021eda70_usa_m2c_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define PushShownMotionKeyframe target_0200d75c
#define PlaySoundIfEnabled target_02005b84
#define SetSpriteAnimationIfChanged target_0200aa6c
#define ClearMotion target_0200d814
#define SetControlVisibility target_0200ea20
#define GetOrbulonRocketAnimation target_021ef6ec
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

PlaySoundIfEnabled();
SetSpriteAnimationIndex();
SetSpriteAnimationIfChanged();
PushShownMotionKeyframe();
ClearMotion();
SetControlVisibility();
short GetOrbulonRocketAnimation();

/* The level is done: a ticker "News Flash!" will slide in at the bottom
 * right; prepares the news studio that follows (OrbulonStage_UpdateLevelUp). */
void OrbulonStage_OnLevelUp(OrbulonStage *stage) {
    stage->levelUpPhase = ORBULON_LEVEL_UP_TICKER;
    stage->newsTouched = 0;
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                     ORBULON_POSE_SETTLES));
    stage->ticker.x = 0;
    stage->ticker.y = 0;
    ClearMotion(stage->ticker.motion);
    PushShownMotionKeyframe(stage->ticker.motion, 0, ORBULON_MAIN_NEWS_FLASH, 304, 146,
                            MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(stage->ticker.motion, 46, ORBULON_MAIN_NEWS_FLASH, 304, 146,
                            MOTION_CURVE_LINEAR);
    PushShownMotionKeyframe(stage->ticker.motion, 60, ORBULON_MAIN_NEWS_FLASH, 188, 146,
                            MOTION_CURVE_LINEAR);
    SPRITE_MOTION_ONCE(&stage->ticker);
    SetControlVisibility(&stage->ticker, 1);
    SetSpriteAnimationIndex(stage->newsLine.image, ORBULON_NEWS_HAPPENING);
    SetSpriteAnimationIndex(stage->professor.image, ORBULON_NEWS_PROFESSOR);
    SetSpriteAnimationIndex(stage->newsPicture.image, ORBULON_NEWS_PICTURE);
    PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_LEVEL_UP);
}
