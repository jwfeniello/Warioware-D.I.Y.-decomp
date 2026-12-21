#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

int PlaySoundEffect();
int SetSpriteAnimationIndex();
int SetControlVisibility();
int _s32_div_f();
int SetSoundPlayTempo();
int ShowOrbulonOverlay();
int GetOrbulonRocketAnimation();
int SetOrbulonBoosterY();
int SetOrbulonBoosterAnimations();

/* A won game: the rocket stands, the small rockets wait below the screens,
 * and the sky is about to scroll 340 pixels. */
void OrbulonStage_OnWon(OrbulonStage *stage) {
    int boosterY;
    int scroll;
    int i;

    SetSpriteAnimationIndex(stage->rocket.image,
                            GetOrbulonRocketAnimation(stage, stage->play.lives,
                                                       ORBULON_POSE_STANDS));
    SPRITE_SPEED(&stage->rocket) = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);
    SetControlVisibility(&stage->rocket, 1);
    scroll = stage->skyScroll;
    stage->skyScrollFrom = scroll;
    stage->skyScrollTo = scroll + ORBULON_PIXELS(340);
    boosterY = ORBULON_PIXELS(640);
    stage->boosterY = boosterY;
    SetOrbulonBoosterY(stage, (stage->boosterY >> 12));
    SetOrbulonBoosterAnimations(stage, ORBULON_MAIN_BOOSTER, ORBULON_BOOSTER_FLIES);
    ShowOrbulonOverlay(stage, 1);
    i = 0;
    do {
        SetControlVisibility(&stage->boosters[i], 1);
        i += 1;
    } while (i < 4);
    STAGE_SET_BG_PRIORITIES();
    PlaySoundEffect(stage->sound, ORBULON_SOUND_WON);
    SetSoundPlayTempo(stage, stage->sound);
}
