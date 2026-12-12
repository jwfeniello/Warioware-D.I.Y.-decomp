/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMicrogameRuntime itcm_01ff9ccc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define SeedMicrogameRandomState target_01ff813c
#define ResetMicrogameObjectState target_01ff90e4
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void SeedMicrogameRandomState(RandomState *random, int seed);
void ResetMicrogameObjectState(MicrogameObject *object);

/* Puts a constructed runtime back to its state before play: clears the
 * per-play flags and timers, resets every object, reseeds the random
 * generator and empties the sound queue. */
void ResetMicrogameRuntime(MicrogameRuntime *runtime, int seed) {
    int slot;
    int object;

    object = 0;
    runtime->wasFrozen = 0;
    runtime->frozen = 0;
    runtime->screenTouched = 0;
    runtime->onceEffectPlayed = 0;
    runtime->time = 0;
    runtime->timeAfterResult = 0;
    runtime->tickRemainder = 0;
    *(int *)runtime->reserved38 = 0;  /* an int that the engine only clears */
    do {
        ResetMicrogameObjectState(&runtime->objects[object]);
        object += 1;
    } while (object < MICROGAME_OBJECTS);
    SeedMicrogameRandomState(&runtime->random, seed);
    slot = 0;
    runtime->sounds.count = 0;
    do {
        runtime->sounds.soundIds[slot] = 0;
        runtime->sounds.x[slot] = 0;
        slot += 1;
    } while (slot < MICROGAME_SOUND_SLOTS);
}
