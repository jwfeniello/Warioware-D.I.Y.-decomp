/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnLevelUp ov022_021ea73c_usa_m2c_sweep_sp2p4_natural_o2p
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define ClearMotion target_0200d814
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

void PlaySoundIfEnabled();
void PushShownMotionKeyframe();
void ClearMotion();
void SetControlVisibility();

/* Hook onLevelUp: starts the level-up screen with the stage's logo sliding
 * in from the right of the bottom screen, at ticks 11 to 30. */
void JimmyTStage_OnLevelUp(JimmyTStage *stage) {
    int i;

    i = 0;
    stage->levelUpStep = JIMMY_LEVEL_UP_LOGO;
    stage->phone = 0;
    do {
        SetControlVisibility(&stage->sparkles[i], 0);
        i += 1;
    } while (i < JIMMY_SPARKLES);
    stage->logo.x = 0;
    stage->logo.y = 0;
    ClearMotion(&stage->logo.motion);
    PushShownMotionKeyframe(&stage->logo.motion, 0U, JIMMY_SEQUENCE_LOGO, 320, 127, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(&stage->logo.motion, 11U, JIMMY_SEQUENCE_LOGO, 320, 127, MOTION_CURVE_LINEAR);
    PushShownMotionKeyframe(&stage->logo.motion, 30U, JIMMY_SEQUENCE_LOGO, 180, 127, MOTION_CURVE_LINEAR);
    stage->logo.motion.control.loop = 0;
    SetControlVisibility(&stage->logo, 1);
    PlaySoundIfEnabled(stage->play.music, JIMMY_MUSIC_LEVEL_UP);
}
