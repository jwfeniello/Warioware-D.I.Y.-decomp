/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnSpeedUp ov024_021ed43c_usa_ast
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIfChanged target_0200aa6c
#define GetOrbulonRocketAnimation target_021ef6ec
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int PlaySoundIfEnabled();
int PlaySoundEffect();
int SetSpriteAnimationIndex();
int SetSpriteAnimationIfChanged();
int SetControlVisibility();
short GetOrbulonRocketAnimation();

/* "SpeedUp": puts the flames under the rocket and the caption to the right
 * of the screen, still hidden (OrbulonStage_UpdateSpeedUp shows them); the
 * sky is about to scroll 682 pixels. */
void OrbulonStage_OnSpeedUp(OrbulonStage *stage)
{
    int scroll;
    int i;
    PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_SPEED_UP);
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                     ORBULON_POSE_STANDS));
    SetSpriteAnimationIndex(stage->flames[0].image, ORBULON_FLAME);
    SetSpriteAnimationIndex(stage->flames[1].image, ORBULON_FLAME);
    for (i = 0; i < 2; i++)
        SetControlVisibility(&stage->flames[i], 0);
    stage->flames[0].x = 128;
    stage->flames[0].y = 50;
    stage->flames[1].x = 128;
    stage->flames[1].y = 50 + ORBULON_SCREEN_STEP;
    SetSpriteAnimationIndex(stage->caption.image, ORBULON_MAIN_CAPTION_SPEED_UP);
    stage->caption.x = 384;
    stage->caption.y = 96;
    SetControlVisibility(&stage->caption, 0);
    scroll = (stage->skyScrollFrom = stage->skyScroll);
    stage->skyScrollTo = scroll + ORBULON_PIXELS(682);
    PlaySoundEffect(stage->sound, ORBULON_SOUND_SPEED_UP);
}
