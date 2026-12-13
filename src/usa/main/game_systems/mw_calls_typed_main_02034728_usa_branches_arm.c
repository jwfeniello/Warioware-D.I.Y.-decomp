/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SeekTempoTiming main_02034728_usa_branches
#define _s32_div_f target_020b3f68
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef int s32;

/* Signed division (runtime helper): numerator / denominator. */
s32 _s32_div_f();

/* Moves a tempo timing block by `elapsed` (20.12 ticks at 120 bpm, may be
 * negative). Before the move it settles the step boundary already
 * crossed: forward past the end of the step (MICROGAME_STEP_TIME, or with
 * swing the long even and short odd steps) to the next step, backward
 * below 0 to the previous one, setting stepReached; swingActive is
 * reloaded from swing whenever the boundary from an odd step to the next
 * even step is crossed, either way. Then both stepTime and position move
 * by elapsed * bpm / 120. */
void SeekTempoTiming(MicrogameTiming *timing, s32 elapsed) {
    s32 time;
    s32 delta;

    timing->stepReached = 0;
    if (timing->swingActive != 0) {
        if (timing->step & 1) {
            time = timing->stepTime;
            if (time >= TIMING_SWING_SHORT_STEP) {
                timing->stepReached = 1;
                timing->step = (s32) (timing->step + 1);
                timing->stepTime = (s32) (timing->stepTime - TIMING_SWING_SHORT_STEP);
                timing->swingActive = (s32) timing->swing;
            }
            if ((elapsed < 0) && ((s32) timing->stepTime < 0)) {
                timing->stepReached = 1;
                timing->step = (s32) (timing->step - 1);
                timing->stepTime = (s32) (timing->stepTime + TIMING_SWING_LONG_STEP);
            }
        } else {
            time = timing->stepTime;
            if (time >= TIMING_SWING_LONG_STEP) {
                timing->stepReached = 1;
                timing->step = (s32) (timing->step + 1);
                timing->stepTime = (s32) (timing->stepTime - TIMING_SWING_LONG_STEP);
            }
            if ((elapsed < 0) && ((s32) timing->stepTime < 0)) {
                timing->stepReached = 1;
                timing->step = (s32) (timing->step - 1);
                timing->stepTime = (s32) (timing->stepTime + TIMING_SWING_SHORT_STEP);
                timing->swingActive = (s32) timing->swing;
            }
        }
    } else {
        if ((s32) timing->stepTime >= MICROGAME_STEP_TIME) {
            timing->stepReached = 1;
            timing->step = (s32) (timing->step + 1);
            timing->stepTime = (s32) (timing->stepTime - MICROGAME_STEP_TIME);
            if (!(timing->step & 1)) {
                timing->swingActive = (s32) timing->swing;
            }
        }
        if ((elapsed < 0) && ((s32) timing->stepTime < 0)) {
            timing->stepReached = 1;
            timing->step = (s32) (timing->step - 1);
            timing->stepTime = (s32) (timing->stepTime + MICROGAME_STEP_TIME);
            if (timing->step & 1) {
                timing->swingActive = (s32) timing->swing;
            }
        }
    }
    delta = _s32_div_f(elapsed * timing->bpm, MICROGAME_TEMPO_BASE);
    timing->position = (s32) (timing->position + delta);
    timing->stepTime = (s32) (timing->stepTime + delta);
}
