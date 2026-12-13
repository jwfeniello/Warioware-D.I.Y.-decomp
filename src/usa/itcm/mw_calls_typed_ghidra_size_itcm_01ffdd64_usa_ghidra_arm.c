/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameCountdown3Due itcm_01ffdd64_usa_ghidra
#define gMicrogameLengthSteps target_020b7d0c
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define MicrogameLengthSteps gMicrogameLengthSteps  /* steps per length setting: { 32, 64 } */
extern int MicrogameLengthSteps[];

/* Signed division by MICROGAME_TICK, written out as the compiler expands it:
 * the plain `/ MICROGAME_TICK` compiles differently here. */
#define WHOLE(value) ((int)((value) + ((unsigned int)((value) >> 11) >> 20)) >> 12)

/* Countdown cue "3": returns 1 once the step counter has moved on from
 * step (length - 13): firstBeat (the step at the first tick of the last
 * simulated frame) is that step and the step of the current time is not.
 * ov020 shows the countdown on it (UpdateSceneSequence). */
int IsMicrogameCountdown3Due(MicrogameRuntime *runtime)

{
  int scaled;
  int due;
  int frameStep;

  frameStep = runtime->firstBeat;
  due = 0;
  if ((frameStep == MicrogameLengthSteps[runtime->game[GAME_LENGTH_SETTING]] - MICROGAME_COUNTDOWN_3) &&
     (scaled = ((runtime->time << 1) / 15),
     frameStep != WHOLE(scaled))) {
    due = 1;
  }
  return due;
}
