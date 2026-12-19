/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnRoundStart ov024_021ebfcc_usa_ast
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define StopSoundEffect target_02005bb0
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
#define SetPlayMusicTempo target_021e41c4
#define SetTrackTempoAndPitch target_021e42ec
#define GetOrbulonRocketAnimation target_021ef6ec
#define _s32_div_f target_020b3f68
#define gPlayTempo target_020c0b70
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int PlaySoundIfEnabled();
int PlaySoundEffect();
int StopSoundEffect();
int SetSpriteAnimationIndex();
int ClearMotion();
int SetControlVisibility();
int SetPlayMusicTempo();
int SetTrackTempoAndPitch();
short GetOrbulonRocketAnimation();
int _s32_div_f();

/* A round starts: the rocket settles at the tempo's speed, everything that
 * flew around it is hidden, the music starts, and the sky is about to
 * scroll 170 pixels. */
void OrbulonStage_OnRoundStart(OrbulonStage *stage)
{
    int scroll;
    int i;
    int j;
    SceneSprite *part;
    SetSpriteAnimationIndex(stage->rocket.image,
                            GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                       ORBULON_POSE_SETTLES));
    SPRITE_SPEED(&stage->rocket) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
    for (i = 0; i < 4; i++)
        SetControlVisibility(&stage->boosters[i], 0);
    SetControlVisibility(&stage->caption, 0);
    for (i = 0; i < 2; i++)
        SetControlVisibility(&stage->flames[i], 0);
    for (j = 0; j < 2; j++) {
        stage->loosePart[j].x = 0;
        stage->loosePart[j].y = 0;
        part = &stage->loosePart[j];
        ClearMotion(part->motion);
        SetControlVisibility(&stage->loosePart[j], 0);
    }
    SetControlVisibility(&stage->ticker, 0);
    StopSoundEffect(stage->play.music, 1);
    PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_ROUND);
    SetPlayMusicTempo(stage);
    STAGE_SET_BG_PRIORITIES();
    scroll = stage->skyScroll;
    stage->skyScrollFrom = scroll;
    stage->skyScrollTo = scroll + ORBULON_PIXELS(170);
    PlaySoundEffect(stage->sound, ORBULON_SOUND_ROUND);
    SetTrackTempoAndPitch(stage, stage->sound);
}
