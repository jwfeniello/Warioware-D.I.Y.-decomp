/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_OnPause ov024_021eed50_usa_m2c
#define OrbulonStage_ShowScore ov024_021ec2bc_usa_m2c
#define OrbulonStage_OnScoreScreen ov024_021ee564_usa_m2c
#define OrbulonStage_OnTimeUp ov024_021ec6d0_usa_m2c
#define PlaySoundIfEnabled target_02005b84
#define StopSoundEffect target_02005bb0
#define SetOrbulonHeight target_021eef68
#define IsPlayedGameWon target_021e42cc
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

PlaySoundIfEnabled();
StopSoundEffect();
SetOrbulonHeight();
int IsPlayedGameWon();  /* nonzero: the microgame was won */

/* The pause stops the stage's own effect. */
void OrbulonStage_OnPause(OrbulonStage *stage) {
    StopSoundEffect(stage->sound, 0);
}

/* Shows the new height: the number of games played, in metres. */
void OrbulonStage_ShowScore(OrbulonStage *stage) {
    int score;

    score = stage->play.gamesPlayed;
    if (score > PLAY_SHOWN_SCORE_MAX)
        score = PLAY_SHOWN_SCORE_MAX;
    SetOrbulonHeight(stage, score);
}

/* The score screen: only its music. */
void OrbulonStage_OnScoreScreen(OrbulonStage *stage) {
    PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_SCORE);
}

/* The time is up: the music for a won or a lost game. */
void OrbulonStage_OnTimeUp(OrbulonStage *stage) {
    int music;

    if (IsPlayedGameWon() != 0)
        music = ORBULON_MUSIC_WON;
    else
        music = ORBULON_MUSIC_LOST;
    PlaySoundIfEnabled(stage->play.music, music);
}
