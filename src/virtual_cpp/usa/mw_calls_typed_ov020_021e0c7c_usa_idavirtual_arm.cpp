/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartPlaySession ov020_021e0c7c_usa_idavirtual
#define StartPlaySessionIntro target_021e4034
#define SetSceneTimerFields target_021e089c
#define ResetRecordBuffer_021e4e04 target_021e4e04
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* A widget list; slot 9 is UpdateWidgetAndChildren in the base vtable. */
struct WidgetList {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
};
extern "C" void SetSceneTimerFields(...);
extern "C" void StartPlaySessionIntro(...);
extern "C" void ResetRecordBuffer_021e4e04(...);

/* Step table entry PLAY_STEP_RESTART: starts a new session. Unlocks input,
 * calls slot 9 of six widget lists, points the step list at the scene's
 * control, clears the score and level, puts the tempo back to 120, resets
 * the round list (and points it at the scene), gives the runtime the
 * tempo, and starts the session intro (StartPlaySessionIntro). */
extern "C" void RestartPlaySession(MicrogamePlay *play) {
  unsigned char *control;

  play->controlFlags &= ~PLAY_INPUT_LOCKED;
  ((WidgetList *)&play->stepList)->slot9();
  ((WidgetList *)&play->pauseMenu)->slot9();
  ((WidgetList *)&play->gameOverPanel)->slot9();
  ((WidgetList *)&play->scorePanel)->slot9();
  ((WidgetList *)&play->list2C2C)->slot9();
  ((WidgetList *)&play->list262C)->slot9();
  /* The null check of a C++ base class conversion. */
  control = (unsigned char *)play;
  if (play != 0)
    control = play->control;
  play->stepList.receiver = control;
  play->gamesPlayed = 0;
  play->level = 0;
  gPlayTempo = PLAY_TEMPO_BASE;
  ResetRecordBuffer_021e4e04(&play->rounds);
  play->rounds.scene = play;
  SetSceneTimerFields(&play->runtime, gPlayTempo);
  StartPlaySessionIntro(play);
}
