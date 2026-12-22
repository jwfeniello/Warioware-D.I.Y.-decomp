#include "wwdiy/mona_stage.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern int gMonaFilmStepEnds[];
void MonaStage_ShowCorridor(MonaStage *),
    MonaStage_WalkToTemple(MonaStage *, StageSprite *, int),
    MonaStage_SetDarkness(MonaStage *, int),
    MonaStage_OpenLight(MonaStage *, int);
}

/* Hook sessionIntroDone: the film from its tick 660 on, so 240 ticks: the
 * explorers walk into the temple, the corridor appears. */
extern "C" int MonaStage_IsSessionIntroDone(MonaStage *stage, int time) {
  int tick = STAGE_TICKS(time);
  if (tick + MONA_FILM_WALK_START >= gMonaFilmStepEnds[stage->sessionIntroStep] &&
      stage->sessionIntroStep < MONA_FILM_LIGHT) {
    ++stage->sessionIntroStep;
    switch (stage->sessionIntroStep) {
    case MONA_FILM_CORRIDOR:
      SetControlVisibility(&stage->explorers, 0);
      SetControlVisibility(&stage->templeFace, 0);
      MonaStage_ShowCorridor(stage);
      break;
    case MONA_FILM_LIGHT:
      break;
    }
  }
  int elapsed =
      stage->sessionIntroStep == 0
          ? tick + MONA_FILM_WALK_START
          : tick + MONA_FILM_WALK_START - gMonaFilmStepEnds[stage->sessionIntroStep - 1];
  switch (stage->sessionIntroStep) {
  case MONA_FILM_WALK:
    MonaStage_WalkToTemple(stage, &stage->explorers, elapsed);
    break;
  case MONA_FILM_CORRIDOR:
    MonaStage_SetDarkness(stage, MONA_DARKNESS_FULL - elapsed / 2);
    break;
  case MONA_FILM_LIGHT:
    MonaStage_OpenLight(stage, elapsed);
    break;
  }
  return tick + MONA_FILM_WALK_START > MONA_FILM_END;
}
