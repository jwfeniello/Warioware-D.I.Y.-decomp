/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_StartSessionIntro ov023_021ecc08_usa_fields
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AddDisplayChild target_02010eb0
#define ClearMotion target_0200d814
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

void SetSpriteAnimationIndex();
void ClearMotion();
void SetControlVisibility();
void AddDisplayChild();
void SetSpriteAnimParams();

/* Before a session (StartPlaySessionIntro): places the film crew, ghosts
 * with pumpkin heads and the "THE END" clapperboard, where the game over
 * screen left them, and prepares the sprites of the close-up that
 * AshleyStage_IsSessionIntroDone shows after it. */
void AshleyStage_StartSessionIntro(AshleyStage *stage)
{
    int i;

    stage->extras[0].x = 221;
    stage->extras[0].y = 112;
    SetControlVisibility(&stage->extras[0], 1);
    SetSpriteAnimationIndex(stage->extras[0].image, ASHLEY_MAIN_DIRECTOR);
    ClearMotion(stage->extras[0].motion);
    stage->extras[1].x = 41;
    stage->extras[1].y = 43;
    SetControlVisibility(&stage->extras[1], 1);
    SetSpriteAnimationIndex(stage->extras[1].image, ASHLEY_MAIN_SOUND_MAN);
    ClearMotion(stage->extras[1].motion);
    stage->extras[2].x = 43;
    stage->extras[2].y = 140;
    SetControlVisibility(&stage->extras[2], 1);
    SetSpriteAnimationIndex(stage->extras[2].image, ASHLEY_MAIN_CAMERA_MAN);
    ClearMotion(stage->extras[2].motion);
    stage->extras[3].x = 135;
    stage->extras[3].y = 111;
    SetControlVisibility(&stage->extras[3], 1);
    SetSpriteAnimationIndex(stage->extras[3].image, ASHLEY_SUB_THE_END);
    ClearMotion(stage->extras[3].motion);
    stage->extras[3].target = SPRITE_TOP_SCREEN;
    stage->red.x = ASHLEY_RED_X;
    stage->red.y = ASHLEY_RED_Y;
    SetSpriteAnimationIndex(stage->red.image, ASHLEY_MAIN_RED_SMIRK);
    SetControlVisibility(&stage->red, 1);
    stage->ashleyHead.x = 123;
    stage->ashleyHead.y = 70;
    SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_EYES);
    SetControlVisibility(&stage->ashleyHead, 1);
    STAGE_USE_SPRITES(&stage->demoAshley, stage->demoSprites);
    stage->demoAshley.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->demoAshley.image, ASHLEY_DEMO_NONE);
    SetControlVisibility(&stage->demoAshley, 0);
    STAGE_USE_SPRITES(&stage->demoAshleyHead, stage->demoSprites);
    stage->demoAshleyHead.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->demoAshleyHead.image, ASHLEY_DEMO_NONE);
    SetControlVisibility(&stage->demoAshleyHead, 0);
    STAGE_USE_SPRITES(&stage->demoAshleyEyes, stage->demoSprites);
    stage->demoAshleyEyes.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->demoAshleyEyes.image, ASHLEY_DEMO_NONE);
    SetControlVisibility(&stage->demoAshleyEyes, 0);
    STAGE_USE_SPRITES(&stage->demoRed, stage->demoSprites);
    stage->demoRed.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->demoRed.image, ASHLEY_DEMO_NONE);
    SetControlVisibility(&stage->demoRed, 0);
    for (i = 0; i < 4; i++)
        AddDisplayChild(&stage->play.list262C, &stage->extras[i]);
    AddDisplayChild(&stage->play.list262C, &stage->red);
    AddDisplayChild(&stage->play.list262C, &stage->ashleyHead);
    AddDisplayChild(&stage->play.list262C, &stage->demoAshley);
    AddDisplayChild(&stage->play.list262C, &stage->demoAshleyHead);
    AddDisplayChild(&stage->play.list262C, &stage->demoAshleyEyes);
    AddDisplayChild(&stage->play.list262C, &stage->demoRed);
    stage->sessionIntroPhase = ASHLEY_SESSION_FADE;
    stage->shownMainBg2 = ASHLEY_NO_PICTURE;
    stage->shownSubBg2 = ASHLEY_NO_PICTURE;
    stage->musicStarted = 0;
    stage->soundPlayed = 0;
}
