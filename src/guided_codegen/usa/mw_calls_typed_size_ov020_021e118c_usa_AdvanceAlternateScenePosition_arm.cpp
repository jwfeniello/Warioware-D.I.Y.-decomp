/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayIntro ov020_021e118c_usa_AdvanceAlternateScenePosition
#define StartPlaySession target_021e32fc
#define IsPlayIntroSkipped target_021e4870
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void StartPlaySession(MicrogamePlay *);
int IsPlayIntroSkipped(MicrogamePlay *);
}

/* Step PLAY_STEP_INTRO: advances the time one tick per frame and calls
 * StartPlaySession once introDone reports the end, or earlier on input
 * (IsPlayIntroSkipped) while the screen is not busy. */
extern "C" void StepPlayIntro(MicrogamePlayScene *scene) {
  MicrogamePlay *play = PLAY(scene);
  play->previousTime = play->time;
  play->time += PLAY_TICK;
  int time = play->time;
  if (scene->introDone(time) || (!gScreens[SCREEN_MAIN].busy && IsPlayIntroSkipped(play)))
    StartPlaySession(play);
}
