/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateLostOutro ov023_021eab18_usa_cache_types
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define SetSpriteAnimationIfChanged target_0200aa6c
#define PlaySoundEffect target_02005ba4
#define SetSoundPlayTempo target_021e42ec
/* NAMES END */
#include "wwdiy/ashley_stage.h"

/* Every frame after a lost game: the inverted picture and, if Ashley is
 * cursed, the pumpkin or the cat's head, which follows the pictures of her
 * that leave it free (43-49). After tick 21 Red hides behind her and a
 * sound plays. */
void AshleyStage_UpdateLostOutro(AshleyStage *stage, int time)
{
    int curse;
    int ticks;
    unsigned int step;
    ticks = STAGE_TICKS(time);
    ShowAshleySceneryStep(stage, ticks, gAshleyLostScenery, ASHLEY_LOST_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, ticks, gAshleyLostFigure, ASHLEY_LOST_FIGURE_STEPS);
    curse = stage->curse;
    if (curse != ASHLEY_CURSE_NONE) {
        step = stage->shownMainBg1 - (ASHLEY_MAIN_ASHLEY_LOST + 2);
        switch (step) {
        case 0:
            if (curse == ASHLEY_CURSE_PUMPKIN)
                SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_PUMPKIN_FAR);
            else
                SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_CAT_FAR);
            SetControlVisibility(&stage->ashleyHead, 1);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (curse == ASHLEY_CURSE_PUMPKIN)
                SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_PUMPKIN);
            else
                SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_CAT);
            SetControlVisibility(&stage->ashleyHead, 1);
            break;
        case 6:
            if (curse == ASHLEY_CURSE_PUMPKIN)
                SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_PUMPKIN_NARROW);
            else
                SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_CAT_NARROW);
            SetControlVisibility(&stage->ashleyHead, 1);
            break;
        default:
            SetControlVisibility(&stage->ashleyHead, 0);
            break;
        }
    }
    if (ticks <= 21)
        return;
    stage->red.x = ASHLEY_RED_PEEK_X;
    stage->red.y = ASHLEY_RED_PEEK_Y;
    SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_PEEK);
    if (stage->soundPlayed)
        return;
    PlaySoundEffect(stage->sound, ASHLEY_SOUND_LOST);
    SetSoundPlayTempo(stage, stage->sound);
    stage->soundPlayed = 1;
}
