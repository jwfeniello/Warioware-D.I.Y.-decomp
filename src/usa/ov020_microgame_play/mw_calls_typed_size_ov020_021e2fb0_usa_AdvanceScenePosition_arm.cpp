/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlaySessionIntro ov020_021e2fb0_usa_AdvanceScenePosition
#define StartPlaySession target_021e32fc
#define IsPlayIntroSkipped target_021e4870
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void StartPlaySession(MicrogamePlay *);
int IsPlayIntroSkipped(MicrogamePlay *);
}

/* Step PLAY_STEP_SESSION_INTRO: advances the time one tick per frame and
 * calls StartPlaySession once sessionIntroDone reports the end, or earlier
 * on skip input (IsPlayIntroSkipped) while the screen is not busy. The
 * counterpart of AdvanceAlternateScenePosition (PLAY_STEP_INTRO). */
extern "C" void StepPlaySessionIntro(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  play->previousTime = play->time;
  play->time += PLAY_TICK;
  int time = play->time;
  if (scene->sessionIntroDone(time) ||
      (!gScreens[SCREEN_MAIN].busy && IsPlayIntroSkipped(play)))
    StartPlaySession(play);
}
