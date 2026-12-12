/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayOutro ov020_021e2020_usa_FinishTimedSceneRound
#define SetControlVisibility target_0200ea20
#define ShowControlWithParams target_02012198
#define IsPlaySessionOver target_021e4fc8
#define HasLevelUps target_021e4d1c
#define SetPlayMusicTempo target_021e41c4
#define PlaySoundIfEnabled target_02005b84
#define ReleaseHandle_0208c230 target_0208c230
#define InsertPlayHighScore target_021e4794
#define gTouchInput target_020c97d8
#define IsTouchPanelTouched target_021e1980
#define SelectNextRoundEntry target_021e4e28
#define SetSceneTimerFields target_021e089c
#define StartPlayLevelUp target_021e3fbc
#define StartPlayRound target_021e3cc0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
extern unsigned char gTouchInput[]; /* the touch panel state */
int IsTouchPanelTouched(unsigned char *), IsPlaySessionOver(PlayRoundList *),
    HasLevelUps(MicrogamePlay *);
void SelectNextRoundEntry(PlayRoundList *), SetSceneTimerFields(MicrogameRuntime *, int),
    StartPlayLevelUp(MicrogamePlay *), SetPlayMusicTempo(MicrogamePlay *),
    StartPlayRound(MicrogamePlay *), PlaySoundIfEnabled(void *, int),
    ReleaseHandle_0208c230(void *, int), ShowControlWithParams(void *, int, int, int, int),
    InsertPlayHighScore(MicrogamePlay *), SetControlVisibility(void *, int),
    PlaySoundEffect(void *, int);
}

/* Music cue after the last of the 13 cues of PLAY_SET_MUSIC_CUES, for the
 * two music players (see UpdateSceneSequence). */
#define MUSIC_CUE_BOSS 0x1b5
#define MUSIC_CUE_BOSS2 0x241
#define GAME_OVER_SOUND 0x17b
/* ReleaseHandle_0208c230 argument: probably the fade-out frames. */
#define MUSIC_FADE_FRAMES 30
/* ShowControlWithParams colour argument of the closing fade. */
#define FADE_SINGLE 1
#define FADE_OTHER 16

/* Step PLAY_STEP_OUTRO: the outro after the result, until
 * PLAY_ROUND_END_TICKS after the microgame's start plus its length (in
 * PLAY_MODE_SINGLE a touch skips to the end). Calls updateWonLifeOutro,
 * updateWonOutro or updateLostOutro every frame, as UpdateSceneTransitionState
 * chose. At the end:
 * - if the session goes on (IsPlaySessionOver is false): a won boss game
 *   gives a life back; the round list picks the next microgame and the
 *   tempo; then the end of a boss game goes to the level-up screen where
 *   HasLevelUps allows it, a tempo rise to the speed-up screen
 *   (not in PLAY_SET_MUSIC_CUES), a coming boss game to the boss screen,
 *   and anything else straight to the next round;
 * - if it ends in modes 1, 3 and 6-11: fade out and leave
 *   (PLAY_MODE_SETS_TO_BOSS records the score first);
 * - otherwise (sessions with lives): the game over screen, with the tempo
 *   back at 120 and the score recorded. */
extern "C" void StepPlayOutro(MicrogamePlayScene *scene) {
  int reached;
  int time;
  int end;
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  end = (play->playLength + PLAY_ROUND_END_TICKS) << 12;
  reached = play->time >= end;
  play->time += PLAY_TICKS_PER_FRAME(gPlayTempo);
  time = play->time - ((play->playLength + PLAY_OUTRO_START_TICKS) << 12);
  if (gPlayMode == PLAY_MODE_SINGLE && IsTouchPanelTouched(gTouchInput))
    play->time = end;
  if (play->runtime.won) {
    if ((play->rounds.boss || play->rounds.flag6) && play->lives < gPlayMaxLives)
      scene->updateWonLifeOutro(time);
    else
      scene->updateWonOutro(time);
  } else
    scene->updateLostOutro(time);
  if (reached || play->time < end)
    return;
  if (!IsPlaySessionOver(&play->rounds)) {
    int boss = play->rounds.boss, flag6 = play->rounds.flag6;
    if (play->runtime.won && (boss || flag6) && play->lives < gPlayMaxLives)
      ++play->lives;
    SelectNextRoundEntry(&play->rounds);
    SetSceneTimerFields(&play->runtime, gPlayTempo);
    if ((boss || flag6) && HasLevelUps(play)) {
      StartPlayLevelUp(play);
      return;
    }
    if (play->rounds.speedUp && !(gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES)) {
      play->time = 0;
      play->previousTime = 0;
      scene->onSpeedUp();
      SetPlayMusicTempo(play);
      PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_SPEED_UP);
    } else if (play->rounds.boss) {
      play->time = 0;
      play->previousTime = 0;
      scene->onBoss();
      PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_BOSS_INTRO);
      if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES) {
        PlaySoundIfEnabled(play->music, MUSIC_CUE_BOSS);
        PlaySoundIfEnabled(play->music2, MUSIC_CUE_BOSS2);
      }
      SetPlayMusicTempo(play);
    } else
      StartPlayRound(play);
    return;
  }
  if (gPlayMode == PLAY_MODE_SINGLE || gPlayMode == PLAY_MODE_THREE ||
      (unsigned)(gPlayMode - PLAY_MODE_UNTIL_WON) <= PLAY_MODE_11 - PLAY_MODE_UNTIL_WON) {
    play->stepList.step = gNoCallback;
    ReleaseHandle_0208c230(play->music, MUSIC_FADE_FRAMES);
    if (gPlayMode == PLAY_MODE_SINGLE)
      ShowControlWithParams(&play->fade, 2, FADE_SINGLE, 1, 1);
    else
      ShowControlWithParams(&play->fade, 2, FADE_OTHER, 1, 1);
    PLAY_SET_CALLBACK(play->fade.done, PLAY_STEP_LEAVE_AFTER_FADE);
    if (gPlayMode == PLAY_MODE_SETS_TO_BOSS)
      InsertPlayHighScore(play);
  } else {
    gPlayTempo = PLAY_TEMPO_BASE;
    SetControlVisibility(&play->pauseButton, 0);
    SetControlVisibility(&play->stepList, 0);
    SetControlVisibility(&play->gameOverPanel, 1);
    PlaySoundEffect(play->music, GAME_OVER_SOUND);
    scene->onGameOver();
    PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_GAME_OVER);
    SetControlVisibility(&play->labels[PLAY_LABEL_TITLE], 0);
    SetControlVisibility(&play->labels[PLAY_LABEL_SUBTITLE], 0);
    InsertPlayHighScore(play);
  }
}
