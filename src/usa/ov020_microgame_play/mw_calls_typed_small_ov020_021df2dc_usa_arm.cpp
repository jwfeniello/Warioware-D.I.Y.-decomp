/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayStage_UpdateBoss ov020_021df2dc_usa_call
#define PlayStage_OnScoreScreen ov020_021df2e0_usa_call
#define PlayStage_UpdateLevelUp ov020_021df2e4_usa_call
#define PlayStage_OnLevelUp ov020_021df2e8_usa_call
#define PlayStage_UpdateScoreScreen ov020_021df2ec_usa_call
#define PlayStage_OnGameOver ov020_021df2f0_usa_call
#define PlayStage_UpdateGameOver ov020_021df2f4_usa_call
#define SetRuntimeTempo ov020_021e089c_usa_call
#define PressPauseButton ov020_021e0a30_usa_call
#define ResumePlay ov020_021e0ab8_usa_call
#define PlayStage_WhilePaused ov020_021e197c_usa_call
#define IsPlayedGameWon ov020_021e42cc_usa_call
#define SetSoundPlayTempo ov020_021e42ec_usa_call
#define PlayStage_OnPause ov020_021e45a4_usa_call
#define PlayStage_OnResume ov020_021e45a8_usa_call
#define ConstructPlayRoundList ov020_021e4de0_usa
#define ResetPlayRoundList ov020_021e4e04_usa_call
#define TogglePlayPause target_021e4354
#define IsSceneVariantSoundEnabled target_021e428c
#define _s32_div_f target_020b3f68
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/widget.h"

extern "C" {
void SetSpriteAnimationIndex(void *image, int animation);
void ClearMotion(void *motion);
void TogglePlayPause(MicrogamePlay *play);
int IsSceneVariantSoundEnabled(MicrogamePlay *play);
int _s32_div_f(int, int);
void NNS_SndPlayerSetTempoRatio(void *sound, int ratio);
void NNS_SndPlayerSetTrackPitch(void *sound, int tracks, int pitch);
}

#define PAUSE_BUTTON_PRESSED 14  /* sprite animation */
#define ALL_TRACKS 0xFFFF
#define PITCH_RANGE 384          /* pitch change when the tempo doubles, in 1/64 semitones: 6 */

/* More of the stage hooks the play scene leaves empty (the first ones are
 * in the file of 021de8a0). */
extern "C" void PlayStage_UpdateBoss(void) {}  /* updateBoss */
extern "C" void PlayStage_OnScoreScreen(void) {}  /* onScoreScreen */
extern "C" void PlayStage_UpdateLevelUp(void) {}  /* updateLevelUp */
extern "C" void PlayStage_OnLevelUp(void) {}  /* onLevelUp */
extern "C" void PlayStage_UpdateScoreScreen(void) {}  /* updateScoreScreen */
extern "C" void PlayStage_OnGameOver(void) {}  /* onGameOver */
extern "C" void PlayStage_UpdateGameOver(void) {}  /* updateGameOver */

/* Sets the tempo a microgame runs at. */
extern "C" void SetRuntimeTempo(volatile MicrogameRuntime *runtime, int tempo) {
  runtime->tempo = tempo;
  *(volatile int *)runtime->reserved10 = tempo;
}

/* Press handler of the pause button: shows it pressed and pauses. */
extern "C" void PressPauseButton(MicrogamePlay *play) {
  SetSpriteAnimationIndex(play->pauseButton.image, PAUSE_BUTTON_PRESSED);
  TogglePlayPause(play);
}

/* Last step of leaving the pause screen: the controls react again and the
 * microgame goes on. */
extern "C" void ResumePlay(MicrogamePlay *play, PlayWidget *widget) {
  ((SceneBase *)play)->control.flags &= ~SCENE_CONTROL_LOCKED;
  ClearMotion(WIDGET_MOTION(widget));
  TogglePlayPause(play);
}

extern "C" void PlayStage_WhilePaused(void) {}  /* the hook whilePaused */

/* Whether the player has won the microgame. Some games of
 * PLAY_MODE_SLOT_8 (those IsSceneVariantSoundEnabled is false for) cannot
 * be lost: they always count as won. */
extern "C" int IsPlayedGameWon(MicrogamePlay *play) {
  if (IsSceneVariantSoundEnabled(play))
    return play->runtime.won;
  return 1;
}

/* Makes a song follow the session's tempo: plays it faster and, in steps
 * of a semitone, higher. */
extern "C" void SetSoundPlayTempo(MicrogamePlay *, void *sound) {
  if (sound != 0) {
    unsigned short ratio = _s32_div_f(gPlayTempo << 8, PLAY_TEMPO_BASE);
    NNS_SndPlayerSetTempoRatio(sound, ratio);
    int pitch = _s32_div_f(PITCH_RANGE * gPlayTempo, PLAY_TEMPO_BASE);
    NNS_SndPlayerSetTrackPitch(sound, ALL_TRACKS, (pitch - PITCH_RANGE) & ~63);
  }
}

extern "C" void PlayStage_OnPause(void) {}  /* the hook onPause */
extern "C" void PlayStage_OnResume(void) {}  /* the hook onResume */

/* Empties the list of microgames to play. The scene's constructor uses the
 * first copy, its setup the second. */
extern "C" void ConstructPlayRoundList(volatile PlayRoundList *rounds) {
  rounds->scene = 0;
  rounds->speedUp = 0;
  rounds->boss = 0;
  rounds->flag6 = 0;
  rounds->count = 0;
  rounds->selectedKind = 0;
  rounds->selectedId = 0;
}

extern "C" void ResetPlayRoundList(volatile PlayRoundList *rounds) {
  rounds->scene = 0;
  rounds->speedUp = 0;
  rounds->boss = 0;
  rounds->flag6 = 0;
  rounds->count = 0;
  rounds->selectedKind = 0;
  rounds->selectedId = 0;
}
