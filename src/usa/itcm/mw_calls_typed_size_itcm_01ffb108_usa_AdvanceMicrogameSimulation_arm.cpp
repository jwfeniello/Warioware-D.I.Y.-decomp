/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceMicrogameSimulation itcm_01ffb108_usa_AdvanceMicrogameSimulation
#define AdvanceTempoTiming target_020348c4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define IsMicrogameTimeUp target_01ffd2b8
#define _s32_div_f target_020b3f68
#define RunMicrogameObjectRules target_01ffb374
#define UpdateMicrogameObjectAnimations target_01ffc1a8
#define UpdateAllMicrogameObjects target_01ffc2a0
#define DrawMicrogameObjectFrame target_01ffdbdc
#define UpdateAttachedObjectPositions target_01ffd420
#define StepMicrogameSimulation AdvanceTempoTiming
extern "C" {
int IsMicrogameTimeUp(MicrogameRuntime *), _s32_div_f(int, int);
void RunMicrogameObjectRules(MicrogameRuntime *, int first),
    UpdateMicrogameObjectAnimations(MicrogameRuntime *, int elapsed),
    UpdateAllMicrogameObjects(MicrogameRuntime *),
    DrawMicrogameObjectFrame(MicrogameRuntime *, int object),
    UpdateAttachedObjectPositions(MicrogameRuntime *, int object, u8 *),
    StepMicrogameSimulation(int *clock, int elapsed);  // advances the tempo timing
}

#define TICK MICROGAME_TICK

// Runs the microgame for `elapsed` (20.12) ticks, one whole tick at a time
// (the rest is kept in tickRemainder): rules, then the step counter, the
// song (Display::update plays a step when the timing block reaches one),
// animation and motion unless frozen, drawing, and the end of the game when
// time runs out. Touch input only counts on the first tick of a frame.
extern "C" void AdvanceMicrogameSimulation(MicrogameRuntime *s, int elapsed) {
  s->tickRemainder += elapsed;
  int first = 1;
  while (s->tickRemainder >= TICK) {
    s->wasFrozen = s->frozen;
    if (s->won || s->lost)
      s->timeAfterResult += elapsed;
    if (IsMicrogameTimeUp(s)) {
      s->time += elapsed;
      s->tickRemainder -= TICK;
      continue;
    }
    RunMicrogameObjectRules(s, first);
    s->beat = _s32_div_f(s->time * 2, 15) / TICK;
    if (first) {
      first = 0;
      s->firstBeat = s->beat;
    }
    s->time += TICK;
    if (IsMicrogameTimeUp(s))
      s->display->timeout();
    else if (s->sendUpdates)
      s->display->update(s->displaySetting, s->tempo, s->flipX);
    if (!s->wasFrozen) {
      UpdateMicrogameObjectAnimations(s, TICK);
      UpdateAllMicrogameObjects(s);
    }
    for (int i = 0; i < MICROGAME_OBJECTS; ++i)
      DrawMicrogameObjectFrame(s, i);
    s->display->tick(TICK);
    if (IsMicrogameTimeUp(s)) {
      // Last tick: run the rules once more, and lose if nothing was decided.
      RunMicrogameObjectRules(s, 0);
      if (!s->won && !s->lost) {
        s->lost = 1;
        s->lostThisTick = 1;
      }
      for (int i = 0; i < MICROGAME_OBJECTS; ++i) {
        if (s->objects[i].active)
          switch (s->objects[i].motion) {
          case MOTION_STILL:
          case MOTION_TRAVELLING:
          case MOTION_WANDERING:
          case MOTION_FOLLOWING:
          case MOTION_LOCKED:
            UpdateAttachedObjectPositions(s, i, 0);
            break;
          }
      }
      for (int i = 0; i < MICROGAME_OBJECTS; ++i)
        DrawMicrogameObjectFrame(s, i);
    }
    s->tickRemainder -= TICK;
    StepMicrogameSimulation(s->clock, TICK);
    if (s->wonThisTick)
      s->display->won();
    if (s->lostThisTick)
      s->display->lost();
  }
}
