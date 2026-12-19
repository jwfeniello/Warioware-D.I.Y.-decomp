/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnPause ov021_021ebb10_usa_m2c
#define MonaStage_StartIntro ov021_021e90cc_usa_m2c
#define MonaStage_OnTimeUp ov021_021e989c_usa_m2c
#define MonaStage_IsIntroDone ov021_021e90d8_usa_m2c
#define MonaStage_OnScoreScreen ov021_021eb814_usa_m2c
#define PlaySoundIfEnabled target_02005b84
#define IsPlayedGameWon target_021e42cc
#define StopSoundEffect target_02005bb0
#define MonaStage_StartFilm target_021ebbb4
#define MonaStage_UpdateFilm target_021ec054
/* NAMES END */
#include "wwdiy/mona_stage.h"

void PlaySoundIfEnabled();
void StopSoundEffect();
void MonaStage_StartFilm();
void MonaStage_UpdateFilm();
int IsPlayedGameWon();

/* Hook onPause: stops the stage's sound effect at once. */
void MonaStage_OnPause(MonaStage *stage) {
    StopSoundEffect(stage->sound, 0);
}

/* Hook startIntro: the film. The arguments stay in their registers. */
void MonaStage_StartIntro(void) {
    MonaStage_StartFilm();
}

/* Hook onTimeUp: the music for the result, which is known by now
 * (IsPlayedGameWon reports whether the game is won). */
void MonaStage_OnTimeUp(MonaStage *stage) {
    int music;

    if (IsPlayedGameWon() != 0) {
        music = MONA_MUSIC_WON;
    } else {
        music = MONA_MUSIC_LOST;
    }
    PlaySoundIfEnabled(stage->play.music, music);
}

/* Hook introDone: one tick of the film, whose result is returned. The
 * arguments and the result stay in their registers. */
void MonaStage_IsIntroDone(void) {
    MonaStage_UpdateFilm();
}

/* Hook onScoreScreen. */
void MonaStage_OnScoreScreen(MonaStage *stage) {
    PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_SCORE_SCREEN);
}
