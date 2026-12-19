/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnBoss ov024_021ed840_usa_ast
#define PlaySoundIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define SetSoundPlayTempo target_021e42ec
#define GetOrbulonRocketAnimation target_021ef6ec
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int PlaySoundIfEnabled();
int PlaySoundEffect();
int SetSpriteAnimationIndex();
int SetSpriteAnimationIfChanged();
int SetControlVisibility();
int SetSoundPlayTempo();
short GetOrbulonRocketAnimation();

/* "BossStage": the rocket sways, the caption waits to the right of the
 * screen, and the sky is about to scroll 682 pixels. */
void OrbulonStage_OnBoss(OrbulonStage *stage)
{
    int scroll;
    PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_BOSS);
    SetSpriteAnimationIfChanged(stage->rocket.image,
                          GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                     ORBULON_POSE_SWAYS));
    SetSpriteAnimationIndex(stage->caption.image, ORBULON_MAIN_CAPTION_BOSS);
    stage->caption.x = 384;
    stage->caption.y = 96;
    SetControlVisibility(&stage->caption, 0);
    scroll = (stage->skyScrollFrom = stage->skyScroll);
    stage->skyScrollTo = scroll + ORBULON_PIXELS(682);
    PlaySoundEffect(stage->sound, ORBULON_SOUND_BOSS);
    SetSoundPlayTempo(stage, stage->sound);
}
