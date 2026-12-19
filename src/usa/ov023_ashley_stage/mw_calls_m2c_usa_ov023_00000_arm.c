/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_ShowScore ov023_021ea210_usa_m2c
#define AshleyStage_OnTimeUp ov023_021ea350_usa_m2c
#define AshleyStage_OnResult ov023_021ea37c_usa_m2c
#define AshleyStage_UpdateResult ov023_021ea398_usa_m2c
#define AshleyStage_OnPlay ov023_021ea2f8_usa_m2c
#define AshleyStage_OnPause ov023_021ed554_usa_m2c
#define AshleyStage_UpdateCommand ov023_021ea2dc_usa_m2c
#define ShowAshleySceneryStep target_021ed7c4
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define PlaySoundIfEnabled target_02005b84
#define StopSoundEffect target_02005bb0
#define SetAshleyScoreDigits target_021ed604
#define IsPlayedGameWon target_021e42cc
/* NAMES END */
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
