#include "wwdiy/ashley_stage.h"

/* Every frame of the game over screen: the light goes on behind Ashley and
 * the caption. Red comes into colour (from tick 57) and smirks (from 94),
 * Ashley's eyes change (from 74). */
void AshleyStage_UpdateGameOver(AshleyStage *stage, int time) {
    int ticks;

    ticks = STAGE_TICKS(time);
    ShowAshleySceneryStep(stage, ticks, gAshleyGameOverScenery,
                                 ASHLEY_GAME_OVER_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, ticks, gAshleyGameOverFigure,
                                 ASHLEY_GAME_OVER_FIGURE_STEPS);
    if (ticks > 73) {
        SetSpriteAnimationIndex(stage->ashleyHead.image, ASHLEY_MAIN_EYES);
        SetControlVisibility(&stage->ashleyHead, 1);
    }
    if (ticks > 93) {
        stage->red.x = ASHLEY_RED_X;
        stage->red.y = ASHLEY_RED_Y;
        SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED_SMIRK);
        return;
    }
    if (ticks <= 56)
        return;
    stage->red.x = ASHLEY_RED_X;
    stage->red.y = ASHLEY_RED_Y;
    SetSpriteAnimationIfChanged(stage->red.image, ASHLEY_MAIN_RED);
}
