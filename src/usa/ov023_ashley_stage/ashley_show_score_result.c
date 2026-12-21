#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

QueueCanvasToVram();
PlaySoundIfEnabled();
StopSoundEffect();
FillTilemapRange();
SetAshleyScoreDigits();
ShowAshleySceneryStep();
int IsPlayedGameWon();  /* nonzero: the microgame was won */

/* Shows the new score, the number of games played. */
void AshleyStage_ShowScore(AshleyStage *stage) {
    int score;

    score = stage->play.gamesPlayed;
    if (score > PLAY_SHOWN_SCORE_MAX)
        score = PLAY_SHOWN_SCORE_MAX;
    SetAshleyScoreDigits(stage, score);
}

/* The time is up: the music for a won or a lost game. */
void AshleyStage_OnTimeUp(AshleyStage *stage) {
    int music;

    if (IsPlayedGameWon() != 0)
        music = ASHLEY_MUSIC_WON;
    else
        music = ASHLEY_MUSIC_LOST;
    PlaySoundIfEnabled(stage->play.music, music);
}

/* The result: from the microgame back to the stage, Ashley's silhouette
 * shrinking away. */
void AshleyStage_OnResult(AshleyStage *stage) {
    ShowAshleySceneryStep(stage, 0, gAshleyCloseScenery, ASHLEY_CLOSE_STEPS);
}

/* The frames after it: the silhouette goes on shrinking. */
void AshleyStage_UpdateResult(AshleyStage *stage, int time) {
    ShowAshleySceneryStep(stage, STAGE_TICKS(time), gAshleyCloseScenery, ASHLEY_CLOSE_STEPS);
}

/* The microgame plays: empties BG2 of both screens. */
void AshleyStage_OnPlay(AshleyStage *stage) {
    QueueCanvasToVram(&stage->blankTile, TARGET_MAIN_BG2, 0);
    QueueCanvasToVram(&stage->blankTile, TARGET_SUB_BG2, 0);
    FillTilemapRange(&gMainBg2, 0);
    FillTilemapRange(&gSubBg2, 0);
}

/* The pause stops the stage's own effect. */
void AshleyStage_OnPause(AshleyStage *stage) {
    StopSoundEffect(stage->sound, 0);
}

/* While the command shows: Ashley's silhouette grows and opens the screen
 * to the microgame. */
void AshleyStage_UpdateCommand(AshleyStage *stage, int time) {
    ShowAshleySceneryStep(stage, STAGE_TICKS(time), gAshleyOpenScenery, ASHLEY_OPEN_STEPS);
}
