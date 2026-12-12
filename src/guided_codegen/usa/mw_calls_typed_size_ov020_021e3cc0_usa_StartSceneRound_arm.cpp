/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPlayRound ov020_021e3cc0_usa_StartSceneRound
#define SetControlVisibility target_0200ea20
#define PlaySoundIfEnabled target_02005b84
#define ShowsRoundButtons target_021e4c80
#define NextMicrogameRandomValue target_01ff8024
#define SetWidgetSpritePriority target_0200a90c
#define SetPlayMusicTempo target_021e41c4
#define CopySceneWidgetState target_0203d4b8
/* NAMES END */

#include "wwdiy/microgame_play.h"
/* The virtual slots of a button that are called here. */
struct PlayButtonClass {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3(int);
};
extern "C" {
void SetControlVisibility(void *, int), SetWidgetSpritePriority(unsigned char *),
    PlaySoundIfEnabled(unsigned char *, int), SetPlayMusicTempo(MicrogamePlay *),
    CopySceneWidgetState(PlayButton *, PlayButton *);
int ShowsRoundButtons(MicrogamePlay *);
unsigned NextMicrogameRandomValue(RandomState *);
}

/* PLAY_SET_MUSIC_CUES: each game of a 13-game level starts a music cue on
 * both players, 4 sequence numbers apart (FinishTimedSceneRound plays the
 * boss cue after them). */
#define MUSIC_CUES 13
#define MUSIC_CUE_STEP 4
#define MUSIC_CUE_FIRST 0x181
#define MUSIC_CUE2_FIRST 0x20d
/* Round buttons: at most this many are shown, at x 112-143 and y 120. */
#define ROUND_BUTTONS 8
#define ROUND_BUTTON_X 112
#define ROUND_BUTTON_X_RANGE 31
#define ROUND_BUTTON_Y 120
#define ROUND_BUTTON_SHOWN 0x40
/* Room for the shuffled indexes of buttons7844 (roundButtonCount). */
#define ROUND_BUTTON_ORDER 24

/* Starts a round: time 0, the countdown hidden at scale 0, step
 * PLAY_STEP_ROUND_INTRO and the command text's zoom callback, the pause
 * button shown. In the modes that play a new game every round it clears
 * gPlayGame. Counts the game (gamesPlayed, at most PLAY_SCORE_MAX, and
 * gamesInLevel); with PLAY_SET_MUSIC_CUES starts the game's music cue.
 * Calls onRoundStart and sets the music tempo. For the sets where
 * ShowsRoundButtons holds, shows up to 8 round buttons: copies of
 * buttons7844 in shuffled order, filled from roundButtons[7] down, each at
 * a random x. */
extern "C" void StartPlayRound(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  play->time = 0;
  play->previousTime = 0;
  SetControlVisibility(&play->widget27DC, 0);
  SetControlVisibility(&play->countdown, 0);
  play->countdown.scaleX = 0;
  play->countdown.scaleY = 0;
  play->countdown.scaled = 1;
  SetWidgetSpritePriority(play->countdown.image);
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_ROUND_INTRO);
  PLAY_SET_CALLBACK(play->commandText.step, PLAY_STEP_COMMAND_ZOOM);
  SetControlVisibility(&play->pauseButton, 1);
  switch (gPlayMode) {
  case PLAY_MODE_TEMPO_RISE:
  case PLAY_MODE_SETS:
  case PLAY_MODE_THREE:
  case PLAY_MODE_PLAYLIST:
  case PLAY_MODE_SETS_TO_BOSS:
    gPlayGame = 0;
    break;
  }
  if (++play->gamesPlayed > PLAY_SCORE_MAX)
    play->gamesPlayed = PLAY_SCORE_MAX;
  ++play->gamesInLevel;
  if (gPlayMode == PLAY_MODE_SETS && gPlaySet == PLAY_SET_MUSIC_CUES) {
    int offset = ((play->gamesInLevel - 1) % MUSIC_CUES) * MUSIC_CUE_STEP;
    PlaySoundIfEnabled(play->music, offset + MUSIC_CUE_FIRST);
    PlaySoundIfEnabled(play->music2, offset + MUSIC_CUE2_FIRST);
  }
  scene->onRoundStart();
  SetPlayMusicTempo(play);
  if (!ShowsRoundButtons(play))
    return;
  for (int i = 0; i < ROUND_BUTTONS; ++i)
    SetControlVisibility(&play->roundButtons[i], 0);
  int count = play->roundButtonCount;
  int order[ROUND_BUTTON_ORDER];
  for (int i = 0; i < count; ++i)
    order[i] = i;
  for (int i = count - 1; i > 0; --i) {
    int j = NextMicrogameRandomValue(&gRandom) % (i + 1);
    int t = order[i];
    order[i] = order[j];
    order[j] = t;
  }
  if (count > ROUND_BUTTONS)
    count = ROUND_BUTTONS;
  for (int i = 0; i < count; ++i) {
    SetControlVisibility(&play->roundButtons[ROUND_BUTTONS - 1 - i], 1);
    /* PlayButton.flags172 as a byte of the button: the field access
     * compiles differently (it folds the offset into the scene address). */
    ((unsigned char *)&play->roundButtons[ROUND_BUTTONS - 1 - i])[0x172] |= ROUND_BUTTON_SHOWN;
    int x = (NextMicrogameRandomValue(&gRandom) & ROUND_BUTTON_X_RANGE) + ROUND_BUTTON_X;
    play->roundButtons[ROUND_BUTTONS - 1 - i].widget.x = x;
    play->roundButtons[ROUND_BUTTONS - 1 - i].widget.y = ROUND_BUTTON_Y;
    CopySceneWidgetState(&play->roundButtons[ROUND_BUTTONS - 1 - i], &play->buttons7844[order[i]]);
    ((PlayButtonClass *)&play->roundButtons[ROUND_BUTTONS - 1 - i])->slot3(0);
  }
}
