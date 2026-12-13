/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayMicrogame ov020_021e1a74_usa_UpdateSceneSequence
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define IsMicrogameCountdown3Due target_01ffdd64
#define IsMicrogameCountdown2Due target_01ffddbc
#define IsMicrogameCountdown1Due target_01ffde14
#define IsMicrogameTimeUp target_01ffd2b8
#define UpdateSpriteImageMatrix target_0200a90c
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define SetPlayMusicTempo target_021e41c4
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
int IsMicrogameCountdown3Due(MicrogameRuntime *), IsMicrogameCountdown2Due(MicrogameRuntime *),
    IsMicrogameCountdown1Due(MicrogameRuntime *), IsMicrogameTimeUp(MicrogameRuntime *);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, int),
    PlaySoundEffect(void *, int), UpdateSpriteImageMatrix(void *),
    UpdateMicrogameInputAndSimulation(MicrogameRuntime *), PlaySoundIfEnabled(void *, int),
    SetPlayMusicTempo(MicrogamePlay *);
}

/* Music cues of the PLAY_SET_MUSIC_CUES set: games cycle through 13 cues of
 * 4 entries each, starting at these numbers for the two music players. */
#define MUSIC_CUE_GAMES 13
#define MUSIC_CUE_STRIDE 4
#define MUSIC_CUE_TIME_UP_WON 0x183
#define MUSIC_CUE_TIME_UP_WON2 0x20f
#define MUSIC_CUE_TIME_UP_LOST 0x184
#define MUSIC_CUE_TIME_UP_LOST2 0x210

/* Countdown image animations and effect sounds for "3", "2", "1". */
#define COUNTDOWN_3_ANIMATION 3
#define COUNTDOWN_SCALE_STEP 512

/* Step PLAY_STEP_PLAY: the microgame plays until its time is up. Runs
 * updatePlay with the time since the microgame started. Unless the
 * microgame is untimed it shows the "3", "2", "1" countdown on the
 * runtime's cues (sprite animation 3-5, effect sound 0-2) and grows the
 * countdown image to full size. Runs the microgame; when its time is up,
 * records how long an untimed one lasted, hides the countdown, moves on to
 * PLAY_STEP_TIME_UP, plays the set's music cue and calls onTimeUp. */
extern "C" void StepPlayMicrogame(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  int time = (play->time += PLAY_TICKS_PER_FRAME(gPlayTempo)) - PLAY_INTRO_TICKS * PLAY_TICK;
  scene->updatePlay(time);
  if (!play->runtime.untimed) {
    if (IsMicrogameCountdown3Due(&play->runtime)) {
      SetControlVisibility(&play->countdown, 1);
      play->countdown.scaleX = 0;
      play->countdown.scaleY = 0;
      SetSpriteAnimationIndex(play->countdown.image, COUNTDOWN_3_ANIMATION);
      PlaySoundEffect(play->effectSounds, 0);
    }
    if (IsMicrogameCountdown2Due(&play->runtime)) {
      SetControlVisibility(&play->countdown, 1);
      play->countdown.scaleX = 0;
      play->countdown.scaleY = 0;
      SetSpriteAnimationIndex(play->countdown.image, COUNTDOWN_3_ANIMATION + 1);
      PlaySoundEffect(play->effectSounds, 1);
    }
    if (IsMicrogameCountdown1Due(&play->runtime)) {
      SetControlVisibility(&play->countdown, 1);
      play->countdown.scaleX = 0;
      play->countdown.scaleY = 0;
      SetSpriteAnimationIndex(play->countdown.image, COUNTDOWN_3_ANIMATION + 2);
      PlaySoundEffect(play->effectSounds, 2);
    }
    /* Bit 3 (visible) by shifts: a mask test compiles differently. */
    if ((unsigned)(play->countdown.flags << 28) >> 31) {
      if (play->countdown.scaleX < PLAY_TICK) {
        play->countdown.scaleX += COUNTDOWN_SCALE_STEP;
        play->countdown.scaleY += COUNTDOWN_SCALE_STEP;
      } else {
        play->countdown.scaleX = PLAY_TICK;
        play->countdown.scaleY = PLAY_TICK;
      }
      UpdateSpriteImageMatrix(play->countdown.image);
    }
  }
  UpdateMicrogameInputAndSimulation(&play->runtime);
  if (!IsMicrogameTimeUp(&play->runtime))
    return;
  if (play->runtime.untimed)
    play->playLength = time / PLAY_TICK;
  SetControlVisibility(&play->countdown, 0);
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_TIME_UP);
  if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES) {
    int cue = ((play->gamesInLevel - 1) % MUSIC_CUE_GAMES) * MUSIC_CUE_STRIDE;
    if (play->runtime.won) {
      PlaySoundIfEnabled(play->music, cue + MUSIC_CUE_TIME_UP_WON);
      PlaySoundIfEnabled(play->music2, cue + MUSIC_CUE_TIME_UP_WON2);
    } else {
      PlaySoundIfEnabled(play->music, cue + MUSIC_CUE_TIME_UP_LOST);
      PlaySoundIfEnabled(play->music2, cue + MUSIC_CUE_TIME_UP_LOST2);
    }
  }
  scene->onTimeUp();
  SetPlayMusicTempo(play);
}
