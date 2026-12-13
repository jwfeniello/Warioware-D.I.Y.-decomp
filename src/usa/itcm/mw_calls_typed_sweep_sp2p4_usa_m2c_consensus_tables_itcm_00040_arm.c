/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMicrogameTimeUp itcm_01ffd2b8_usa_m2c_consensus_tables_sweep_sp2p4_array1
#define IsMicrogameEndDelayElapsed itcm_01ffd368_usa_m2c_consensus_tables_sweep_sp2p4_array1
#define _s32_div_f target_020b3f68
#define gMicrogameLengthSteps target_020b7d0c
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define MicrogameLengthSteps gMicrogameLengthSteps  /* steps per length setting: { 32, 64 } */
extern int MicrogameLengthSteps[];
int _s32_div_f(int, int);

/* Whole steps in a 20.12 tick count: a step is 7.5 ticks. */
#define STEPS(time) (_s32_div_f((time) * 2, 15) / MICROGAME_TICK)

/* Returns whether the microgame is over. A timed microgame ends when the
 * step counter reaches the length (32 or 64 steps). An untimed one ends on
 * a bar line (every 32 steps) once 8 steps have passed since the result. */
int IsMicrogameTimeUp(MicrogameRuntime *runtime) {
    unsigned char length;

    if ((runtime->untimed != 0) ||
        (length = runtime->game[GAME_LENGTH_SETTING], (length == MICROGAME_LENGTH_UNTIMED))) {
        if (STEPS(runtime->timeAfterResult) >= MICROGAME_END_DELAY_STEPS) {
            if (!(STEPS(runtime->time) & (MICROGAME_BAR_STEPS - 1))) {
                return 1;
            }
        }
        return 0;
    }
    if (MicrogameLengthSteps[length] <= STEPS(runtime->time)) {
        return 1;
    }
    return 0;
}

/* Like IsMicrogameTimeUp, two steps later: true from 2 steps after the
 * length, or for an untimed microgame on step 2 of a bar once 8 steps have
 * passed since the result. */
int IsMicrogameEndDelayElapsed(MicrogameRuntime *runtime) {
    unsigned char length;

    if ((runtime->untimed != 0) ||
        (length = runtime->game[GAME_LENGTH_SETTING], (length == MICROGAME_LENGTH_UNTIMED))) {
        if (STEPS(runtime->timeAfterResult) >= MICROGAME_END_DELAY_STEPS) {
            if ((STEPS(runtime->time) & (MICROGAME_BAR_STEPS - 1)) == MICROGAME_END_EXTRA_STEPS) {
                return 1;
            }
        }
        return 0;
    }
    if (MicrogameLengthSteps[length] + MICROGAME_END_EXTRA_STEPS <= STEPS(runtime->time)) {
        return 1;
    }
    return 0;
}
