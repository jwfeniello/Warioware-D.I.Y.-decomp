#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int PlaySoundIfEnabled();
int PlaySoundEffect();
int StopSoundEffect();
int SetSpriteAnimationIndex();
int ClearMotion();
int SetControlVisibility();
int SetPlayMusicTempo();
int SetSoundPlayTempo();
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
    SetSoundPlayTempo(stage, stage->sound);
}
